#include "Scene1.h"

#include <imgui.h>

#include <iostream>

namespace ex2 {

void Scene1::init() {
    box.setPos(glm::vec3(0));
    box.setRot(glm::quat(glm::radians(glm::vec3(0, 0, 90))));
    glm::vec3 local = glm::inverse(box.getRot()) * (xi_0 - box.getPos());
    vi_0 = box0.getUdpdateAt(local).second;

    box.applyForceAt(glm::vec3(1, 1, 0), glm::vec3(0.3, 0.5, 0.25) - box.getPos());
    box.integrate(dt);

    std::tie(xi, vi) = box.getUdpdateAt(local);

    glm::vec3 x = box0.getPos();
    glm::vec3 v = box0.getLinearVel();
    glm::quat r = box0.getRot();
    glm::vec3 w = box0.getAngularVel();

    std::cout << "At t = 0:" << std::endl;
    std::cout << "x_cm = (" << x.x << ", " << x.y << ", " << x.z << ")" << std::endl;
    std::cout << "v_cm = (" << v.x << ", " << v.y << ", " << v.z << ")" << std::endl;
    std::cout << "r (w, x, y, z) = (" << r.w << ", " << r.x << ", " << r.y << ", " << r.z << ")" << std::endl;
    std::cout << "omega = (" << w.x << ", " << w.y << ", " << w.z << ")" << std::endl;
    std::cout << "x_i = (" << xi_0.x << ", " << xi_0.y << ", " << xi_0.z << ")" << std::endl;
    std::cout << "v_i = (" << vi_0.x << ", " << vi_0.y << ", " << vi_0.z << ")" << std::endl;

    x = box.getPos();
    v = box.getLinearVel();
    r = box.getRot();
    w = box.getAngularVel();

    std::cout << "At t = " << dt << ":" << std::endl;
    std::cout << "x_cm = (" << x.x << ", " << x.y << ", " << x.z << ")" << std::endl;
    std::cout << "v_cm = (" << v.x << ", " << v.y << ", " << v.z << ")" << std::endl;
    std::cout << "r (w, x, y, z) = (" << r.w << ", " << r.x << ", " << r.y << ", " << r.z << ")" << std::endl;
    std::cout << "omega = (" << w.x << ", " << w.y << ", " << w.z << ")" << std::endl;
    std::cout << "x_i = (" << xi.x << ", " << xi.y << ", " << xi.z << ")" << std::endl;
    std::cout << "v_i = (" << vi.x << ", " << vi.y << ", " << vi.z << ")" << std::endl;
}

void Scene1::onDraw(Renderer& renderer) {
    renderer.drawWireCube(glm::vec3(0), glm::vec3(5), glm::vec3(1));
}

void Scene1::onGUI() {
    ImGui::Begin("Output", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

    glm::vec3 x = box0.getPos();
    glm::vec3 v = box0.getLinearVel();
    glm::quat r = box0.getRot();
    glm::vec3 w = box0.getAngularVel();

    ImGui::Text("At t = 0:");
    ImGui::Text("x_cm = (%g, %g, %g)", x.x, x.y, x.z);
    ImGui::Text("v_cm = (%g, %g, %g)", v.x, v.y, v.z);
    ImGui::Text("r (w, x, y, z) = (%g, %g, %g, %g)", r.w, r.x, r.y, r.z);
    ImGui::Text("omega = (%g, %g, %g)", w.x, w.y, w.z);
    ImGui::Text("x_i = (%g, %g, %g)", xi_0.x, xi_0.y, xi_0.z);
    ImGui::Text("v_i = (%g, %g, %g)", vi_0.x, vi_0.y, vi_0.z);

    x = box.getPos();
    v = box.getLinearVel();
    r = box.getRot();
    w = box.getAngularVel();

    ImGui::Separator();
    ImGui::Text("At t = %g:", dt);
    ImGui::Text("x_cm = (%g, %g, %g)", x.x, x.y, x.z);
    ImGui::Text("v_cm = (%g, %g, %g)", v.x, v.y, v.z);
    ImGui::Text("r (w, x, y, z) = (%g, %g, %g, %g)", r.w, r.x, r.y, r.z);
    ImGui::Text("omega = (%g, %g, %g)", w.x, w.y, w.z);
    ImGui::Text("x_i = (%g, %g, %g)", xi.x, xi.y, xi.z);
    ImGui::Text("v_i = (%g, %g, %g)", vi.x, vi.y, vi.z);

    ImGui::End();
}

void Scene1::simulateStep() {

}

} // namespace ex2

