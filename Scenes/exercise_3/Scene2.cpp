#include "Scene2.h"
#include <imgui.h>

namespace ex3 {

void Scene2::init() {

    // random noise initialization
    int size = 16;
    std::vector<std::vector<float>> initialT(size + 2, std::vector<float>(size + 2, 0.0f));
    for (int i = 1; i < size; i++) {
        for (int j = 1; j < size; j++) {
            initialT[i][j] = (float)(random() % 100) / 100.0f;
        }
    }

    pde.initializeTemperature(initialT);

    pde.diffusivity = 0.1f;
    pde.dt = 0.01f;
}

void Scene2::onDraw(Renderer& renderer) {
    renderer.drawWireCube(glm::vec3(0), glm::vec3(1), glm::vec3(1));
    pde.drawTemperature(renderer, scale);
}

void Scene2::onGUI() {
    ImGui::SliderFloat("Diffusivity", &pde.diffusivity, 0.001f, 1.0f, "%.3f", ImGuiSliderFlags_Logarithmic);
    ImGui::SliderFloat("DeltaTime", &pde.dt, 0.001f, 0.1f, "%.3f", ImGuiSliderFlags_Logarithmic);
    ImGui::SliderFloat("Scale", &scale, 0.001f, 1.0f, "%.3f", ImGuiSliderFlags_Logarithmic);
    auto eulerStep = ImGui::Button("Explicit Euler step");
    if (eulerStep)
        pde.explicitEuler();
}

void Scene2::simulateStep() {}

} // namespace ex3