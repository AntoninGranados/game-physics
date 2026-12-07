#include "Scene1.h"

#include <imgui.h>

#include <iostream>

namespace ex2 {

void Scene1::init() {
    box.setPos(glm::vec3(0));
    box.setRot(glm::quat(glm::radians(glm::vec3(0, 0, 90))));
    glm::vec3 local = glm::inverse(box.getRot()) * (xi_0 - box.getPos());

    box.applyForceAt(glm::vec3(1, 1, 0), glm::vec3(0.3, 0.5, 0.25) - box.getPos());
    box.integrate(dt);

    std::tie(xi, vi) = box.getUdpdateAt(local);

    std::cout << "At t = 0:" << std::endl;
    std::cout << "x_i = (" << xi_0.x << ", " << xi_0.y << ", " << xi_0.z << ")" << std::endl;
    std::cout << "And at t = " << dt << ":" << std::endl;
    std::cout << "x_i = (" << xi.x << ", " << xi.y << ", " << xi.z << ")" << std::endl;
    std::cout << "v_i = (" << vi.x << ", " << vi.y << ", " << vi.z << ")" << std::endl;
}

void Scene1::onDraw(Renderer& renderer) {
    renderer.drawWireCube(glm::vec3(0), glm::vec3(5), glm::vec3(1));
}

void Scene1::onGUI() {
    ImGui::Begin("Output", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

    ImGui::Text("At t = 0:");
    ImGui::Text("x_i = (%g, %g, %g)", xi_0.x, xi_0.y, xi_0.z);
    ImGui::Text("And at t = %g:", dt);
    ImGui::Text("x_i = (%g, %g, %g)", xi.x, xi.y, xi.z);
    ImGui::Text("v_i = (%g, %g, %g)", vi.x, vi.y, vi.z);

    ImGui::End();
}

void Scene1::simulateStep() {

}

} // namespace ex2

