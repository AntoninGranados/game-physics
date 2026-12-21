#include "Scene5.h"

#include <algorithm>
#include <cmath>

#include <imgui.h>

namespace ex3 {

void Scene5::init() {
    domain.initGrid(n, m, p, shape);
}

void Scene5::onDraw(Renderer& renderer) {
    float cw = (x[1] - x[0]) / n;
    float ch = (y[1] - y[0]) / m;
    float cd = (z[1] - z[0]) / p;

    glm::vec3 center = {
        (x[0] + x[1]) * 0.5f, (y[0] + y[1]) * 0.5f, (z[0] + z[1]) * 0.5f
    };
    renderer.drawWireCube(center, {x[1] - x[0], y[1] - y[0], z[1] - z[0]}, glm::vec3(1));

    const std::vector<float>& grid = domain.getGrid();
    for (int k = 0; k < p; k++) {
        for (int j = 0; j < m; j++) {
            for (int i = 0; i < n; i++) {
                float value = grid[i + n * (j + m * k)];
                if (std::abs(value) < hideBelow) continue;

                glm::vec3 color = cmap((value + 2.0f) / 4.0f);
                glm::vec3 position = {
                    x[0] + (i + 0.5f) * cw,
                    y[0] + (j + 0.5f) * ch,
                    z[0] + (k + 0.5f) * cd
                };
                renderer.drawCube(
                    position, glm::quat(1, 0, 0, 0),
                    {cw, ch, cd}, glm::vec4(color, 1.0f)
                );
            }
        }
    }

    ImGuiIO& io = ImGui::GetIO();
    if (io.WantCaptureMouse || !ImGui::IsMouseDown(ImGuiMouseButton_Right)) return;

    float ndcX = 2.0f * io.MousePos.x / io.DisplaySize.x - 1.0f;
    float ndcY = 1.0f - 2.0f * io.MousePos.y / io.DisplaySize.y;
    float tanHalfFov = glm::tan(glm::radians(renderer.camera.fov) * 0.5f);

    glm::vec3 origin = renderer.camera.position;
    glm::vec3 direction = glm::normalize(
        -renderer.camera.forward()
        + ndcX * renderer.camera.aspectRatio() * tanHalfFov * renderer.camera.right()
        + ndcY * tanHalfFov * renderer.camera.up()
    );

    glm::vec3 lo = {x[0], y[0], z[0]};
    glm::vec3 hi = {x[1], y[1], z[1]};
    glm::vec3 inv = 1.0f / direction;
    glm::vec3 t0 = (lo - origin) * inv;
    glm::vec3 t1 = (hi - origin) * inv;
    glm::vec3 tNear = glm::min(t0, t1);
    glm::vec3 tFar = glm::max(t0, t1);

    float tEnter = std::max({tNear.x, tNear.y, tNear.z});
    float tExit = std::min({tFar.x, tFar.y, tFar.z});
    if (tEnter > tExit || tExit < 0.0f) return;
    tEnter = std::max(tEnter, 0.0f);

    glm::vec3 hit = origin + tEnter * direction;
    float step = 0.5f * std::min({cw, ch, cd});
    for (float t = tEnter; t <= tExit; t += step) {
        glm::vec3 point = origin + t * direction;
        int i = std::clamp(int((point.x - x[0]) / cw), 0, n - 1);
        int j = std::clamp(int((point.y - y[0]) / ch), 0, m - 1);
        int k = std::clamp(int((point.z - z[0]) / cd), 0, p - 1);
        if (std::abs(domain.getT(i, j, k)) >= hideBelow) {
            hit = point;
            break;
        }
    }

    for (int k = 0; k < p; k++) {
        for (int j = 0; j < m; j++) {
            for (int i = 0; i < n; i++) {
                float dx = hit.x - (x[0] + (i + 0.5f) * cw);
                float dy = hit.y - (y[0] + (j + 0.5f) * ch);
                float dz = hit.z - (z[0] + (k + 0.5f) * cd);
                float T = std::exp(-(dx*dx + dy*dy + dz*dz) / (radius * radius)) * temperature;
                domain.setT(i, j, k, domain.getT(i, j, k) + T);
            }
        }
    }
}

void Scene5::onGUI() {
    ImGui::SliderFloat("dt", &dt, 0.0f, 0.1f, "%.4f", ImGuiSliderFlags_Logarithmic);
    if (ImGui::SliderFloat("nu", &nu, 0.0f, 1.0f)) {
        domain.setNu(nu);
    }

    ImGui::SeparatorText("Domain");
    const char* methods[] = { "Explicit", "Implicit" };
    ImGui::Combo("Simulation method", (int*)&method, methods, IM_ARRAYSIZE(methods));

    const char* shapes[] = { "Empty", "Noise", "Blob", "Sine" };
    ImGui::Combo("Initialization", (int*)&shape, shapes, IM_ARRAYSIZE(shapes));

    Extent3D extent = { x, y, z };
    float extentMin = -5.0f, extentMax = 5.0f;
    if (ImGui::SliderScalarN("Extent", ImGuiDataType_Float, (float*)extent.data(), 6, &extentMin, &extentMax)) {
        x = extent[0]; y = extent[1]; z = extent[2];
        domain = Domain(extent, nu);
        domain.initGrid(n, m, p, shape);
    }

    int res[3] = { n, m, p };
    if (ImGui::SliderInt3("Resolution", res, 1, 32)) {
        n = res[0]; m = res[1]; p = res[2];
        domain.initGrid(n, m, p, shape);
    }

    if (ImGui::Button("Init")) domain.initGrid(n, m, p, shape);

    ImGui::SeparatorText("Rendering");
    ImGui::SliderFloat("Hide below |T|", &hideBelow, 0.0f, 4.0f);

    ImGui::SeparatorText("Interaction");
    ImGui::Text("Hold RMB to paint temperature");
    ImGui::SliderFloat("Radius", &radius, 0.0f, 2.0f);
    ImGui::SliderFloat("Temperature", &temperature, -8.0f, 8.0f);
}

void Scene5::simulateStep() {
    appTime += ImGui::GetIO().DeltaTime;

    const int MAX_ITER = 50;
    int iter = 0;
    while (iter < MAX_ITER && appTime > simTime) {
        domain.step(method, dt);
        simTime += dt;
        iter++;
    }
}

} // namespace ex3
