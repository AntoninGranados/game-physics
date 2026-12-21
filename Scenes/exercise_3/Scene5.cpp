#include "Scene5.h"
#include <imgui.h>

namespace ex3 {

void Scene5::init() {

    // uniform initialization
    std::vector<std::vector<std::vector<float>>> initialT(size_x + 2, std::vector<std::vector<float>>(size_y + 2, std::vector<float>(size_z + 2, 0.0f)));
    pde.initializeTemperature(initialT);

    pde.diffusivity = 0.005f;
    pde.dt = 0.001f;
}

void Scene5::onDraw(Renderer& renderer) {

    camera_matrix = renderer.camera.viewMatrix;
    projection_matrix = renderer.camera.projectionMatrix();

    renderer.drawWireCube(glm::vec3(0), glm::vec3(1), glm::vec3(1));
    pde.drawTemperature(renderer);
}

void Scene5::onGUI() {
    ImGui::SliderInt("Size x", &size_x, 1, 100, "%d", 1);
    ImGui::SliderInt("Size y", &size_y, 1, 100, "%d", 1);
    ImGui::SliderFloat("Diffusivity", &pde.diffusivity, 0.001f, 1.0f, "%.3f", ImGuiSliderFlags_Logarithmic);
    ImGui::SliderFloat("DeltaTime", &pde.dt, 0.001f, 0.1f, "%.3f", ImGuiSliderFlags_Logarithmic);
    ImGui::SliderFloat("Scale", &scale, 0.001f, 1.0f, "%.3f", ImGuiSliderFlags_Logarithmic);
    ImGui::SliderFloat("Heat on click", &heat, 0.01f, 10.0f, "%.3f", ImGuiSliderFlags_Logarithmic);
    ImGui::Combo("Method", &method, "Explicit\0Implicit\0");
    auto play_pause = ImGui::Button("Play / Pause");
    auto reload = ImGui::Button("Reload");
    if (play_pause)
        pause = !pause;
    if (reload)
        init();
}

void Scene5::simulateStep() {

    // compute one step
    if (!pause) {
        switch (method) {
            case 0: pde.explicitEuler();
            case 1: pde.implicitEuler();
        }
    }

    // mouse detection
    if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        const ImVec2 mousePosition = ImGui::GetMousePos();
        const glm::vec2 ndc(
            2.0f * (mousePosition.x - viewport->Pos.x) / viewport->Size.x - 1.0f,
            1.0f - 2.0f * (mousePosition.y - viewport->Pos.y) / viewport->Size.y
        );
        const glm::mat4 inverseViewProjection = glm::inverse(projection_matrix * camera_matrix);
        const glm::vec4 nearH = inverseViewProjection * glm::vec4(ndc, -1.0f, 1.0f);
        const glm::vec4 farH = inverseViewProjection * glm::vec4(ndc, 1.0f, 1.0f);

        const glm::vec3 nearPoint = glm::vec3(nearH) / nearH.w;
        const glm::vec3 farPoint  = glm::vec3(farH) / farH.w;
        const glm::vec3 rayDirection = glm::normalize(farPoint - nearPoint);
        const glm::vec3 planeNormal(0.0f, 0.0f, 1.0f);
        const float denominator = glm::dot(rayDirection, planeNormal);

        if (std::abs(denominator) > 1e-6f) {
            const float distance = - glm::dot(nearPoint, planeNormal) / denominator;
            if (distance >= 0.0f) {
                glm::vec3 position = nearPoint + distance * rayDirection;
                pde.addHeat(position.x, position.y, position.z, heat);
            }
        }
    }
}

} // namespace ex3