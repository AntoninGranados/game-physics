#include "Scene4.h"

#include <imgui.h>

namespace ex3 {

void Scene4::init() {
    domain.initGrid(n, m, shape);
}

void Scene4::onDraw(Renderer& renderer) {
    float ar = renderer.camera.aspectRatio();
    renderer.drawImage(
        domain.getGrid(), m, n,
        -2, 2, Colormap("bwr"),
        {0, 0}, {1.0/ar, 1.0}
    );

    ImGuiIO& io = ImGui::GetIO();
    if (!io.WantCaptureMouse && ImGui::IsMouseDown(ImGuiMouseButton_Right)) {
        float mx = (2.0f * io.MousePos.x / io.DisplaySize.x - 1.0f) * ar;
        float my = 1.0f - 2.0f * io.MousePos.y / io.DisplaySize.y;

        float fx = (mx + 1.0f) * 0.5f * n;
        float fy = (1.0f - my) * 0.5f * m;

        float cellW = (x[1] - x[0]) / n;
        float cellH = (y[1] - y[0]) / m;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                float dx = (fx - (i + 0.5f)) * cellW;
                float dy = (fy - (j + 0.5f)) * cellH;
                float T = std::exp(-(dx*dx + dy*dy) / (radius * radius)) * temperature;
                domain.setT(i, j, domain.getT(i, j) + T);
            }
        }
    }
}

void Scene4::onGUI() {
    ImGui::SliderFloat("dt", &dt, 0.0f, 0.1f, "%.4f", ImGuiSliderFlags_Logarithmic);
    if (ImGui::SliderFloat("nu", &nu, 0.0f, 1.0f)) {
        domain.setNu(nu);
    }

    ImGui::SeparatorText("Domain");
    const char* methods[] = { "Explicit", "Implicit" };
    ImGui::Combo("Simulation method", (int*)&method, methods, IM_ARRAYSIZE(methods));

    const char* shapes[] = { "Empty", "Noise", "Blob", "Sine" };
    ImGui::Combo("Initialization", (int*)&shape, shapes, IM_ARRAYSIZE(shapes));

    Extent2D extent = { x, y };
    if (ImGui::SliderFloat4("Extent", (float*)extent.data(), -5, 5)) {
        x = extent[0]; y = extent[1];
        domain = Domain(extent, nu);
        domain.initGrid(n, m, shape);
    }

    int res[2] = { n, m };
    if (ImGui::SliderInt2("Resolution", res, 1, 64)) {
        n = res[0]; m = res[1];
        domain.initGrid(n, m, shape);
    }

    if (ImGui::Button("Init")) domain.initGrid(n, m, shape);

    ImGui::SeparatorText("Interaction");
    ImGui::Text("Hold RMB to add a gaussian temperature blob");
    ImGui::SliderFloat("Radius", &radius, 0.0f, 2.0f);
    ImGui::SliderFloat("Temperature", &temperature, -20.0f, 20.0f);
}

void Scene4::simulateStep() {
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

