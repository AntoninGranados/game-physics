#include "Scene1.h"
#include "Scenes/exercice_3/Domain.h"

#include <imgui.h>

#include <iostream>

namespace ex3 {

void Scene1::init() {
    domain.setT0(T0);
    domain.step(EXPLICIT, dt);

    std::cout << "At t = 0:" << std::endl;
    std::cout << "T[0](1, 3) = " << T0[1][3] << std::endl;
    std::cout << "T[0](0, 3) = " << T0[0][3] << std::endl;
    std::cout << "T[0](0, 5) = " << T0[0][5] << std::endl;

    std::cout << "At t = " << dt << ":" << std::endl;
    std::cout << "T[1](1, 3) = " << domain.getT(1, 3) << std::endl;
    std::cout << "T[1](0, 3) = " << domain.getT(0, 3) << std::endl;
    std::cout << "T[1](0, 5) = " << domain.getT(0, 5) << std::endl;
}

void Scene1::onDraw(Renderer& renderer) {
    renderer.drawWireCube(glm::vec3(0), glm::vec3(5), glm::vec3(1));
}

void Scene1::onGUI() {
    ImGui::Begin("Output", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

    ImGui::Text("At t = 0:\n");
    ImGui::Text("T[0](1, 3) = %g\n", T0[1][3]);
    ImGui::Text("T[0](0, 3) = %g\n", T0[0][3]);
    ImGui::Text("T[0](0, 5) = %g\n", T0[0][5]);

    ImGui::Text("At t = %g:\n", dt);
    ImGui::Text("T[1](1, 3) = %g\n", domain.getT(1, 3));
    ImGui::Text("T[1](0, 3) = %g\n", domain.getT(0, 3));
    ImGui::Text("T[1](0, 5) = %g\n", domain.getT(0, 5));

    ImGui::End();
}

void Scene1::simulateStep() {
}

} // namespace ex3

