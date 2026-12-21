#include "Scene3.h"
#include <iostream>
#include <imgui.h>

namespace ex2 {

void Scene3::init() {

    float pi = 3.1415f;

    // first box
    Box box1;
    box1.center_of_mass = glm::vec3(2, 0, 0);
    box1.linear_velocity = glm::vec3(-1, 0, 0);
    system.addBox(box1);

    // second box
    Box box2;
    box2.center_of_mass = glm::vec3(-2, 0, 0);
    box2.linear_velocity = glm::vec3(1, 0, 0);
    box2.orientation = glm::quat(cos(pi / 8.0f), 0, 0, sin(pi / 8.0f));
    box2.orientation *= glm::quat(cos(pi / 8.0f), 0, sin(pi / 8.0f), 0);
    system.addBox(box2);
}

void Scene3::onDraw(Renderer& renderer) {

    // draw each box
    for (Box& box : system.boxes) {
        renderer.drawCube(box.center_of_mass, box.orientation, glm::vec3(box.width, box.height, box.depth), glm::vec4(1, 0, 0, 1));
    }

    // axes based on the camera position
    cameraMatrix = renderer.camera.viewMatrix;
    cameraProjection = renderer.camera.projectionMatrix();
    cameraPosition = renderer.camera.position;
    fwd = inverse(cameraMatrix) * glm::vec4(0, 0, 1, 0);
    right = inverse(cameraMatrix) * glm::vec4(1, 0, 0, 0);
    up = inverse(cameraMatrix) * glm::vec4(0, 1, 0, 0);
}

void Scene3::onGUI() {
    ImGui::SliderFloat("DeltaTime", &dt, 0.001f, 0.1f, "%.3f", ImGuiSliderFlags_Logarithmic);
}

void Scene3::simulateStep() {

    // compute Euler step
    system.eulerStep(dt);

}

} // namespace ex2