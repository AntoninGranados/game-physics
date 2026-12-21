#include "Scene1.h"
#include <imgui.h>

namespace ex3 {

void Scene1::init() {

    pde.width = 2;
    pde.height = 4;

    std::vector<std::vector<float>> initialT = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 6, 5, 1, -1, -2, -1, 0},
        {0, 4, 3, 0, -1, -3, -1, 0},
        {0, 3, 2, -1, -2, -4, -2, 0},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };
    pde.initializeTemperature(initialT);

    pde.printSingleExplicitEuler(2, 4);
    pde.printSingleExplicitEuler(1, 4);
    pde.printSingleExplicitEuler(1, 6);
}

void Scene1::onDraw(Renderer& renderer) {
    renderer.drawWireCube(glm::vec3(0), glm::vec3(2, 4, 1), glm::vec3(1));
    pde.drawTemperature(renderer, 0.1);
}

void Scene1::onGUI() {
    auto step = ImGui::Button("Explicit Euler step");
    if (step)
        pde.explicitEuler();
}

void Scene1::simulateStep() {}

} // namespace ex3