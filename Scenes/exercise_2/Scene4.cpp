#include "Scene4.h"
#include <iostream>
#include <imgui.h>

namespace ex2 {

void Scene4::init() {

    system.boxes.clear();
    
    // plane
    Plane plane;
    plane.normal = glm::vec3(0, 0, 1);
    plane.point = glm::vec3(0);
    system.addPlane(plane);

    // bricks
    for (int i = - n / 2; i < n / 2; i++) {
        for (int j = 0; j < n; j++) {
            Box box;
            box.center_of_mass = glm::vec3(0, 0.5f + i * 1.1f, j * 1.1f);
            box.width = 0.5f;
            box.height = 1.0f;
            box.depth = 0.5f;
            box.mass = 1.0f;
            box.color = glm::vec4(0.6, 0.25, 0, 1);
            system.addBox(box);
        }
    }
}

void Scene4::onDraw(Renderer& renderer) {

    // draw each plane
    for (Plane& plane : system.planes) {
        renderer.drawCube(plane.point, plane.normal, glm::vec3(10, 10, 0.1), glm::vec4(1, 1, 1, 1));
    }

    // draw each box
    for (Box& box : system.boxes) {
        renderer.drawCube(box.center_of_mass, box.orientation, glm::vec3(box.width, box.height, box.depth), box.color);
    }

    // axes based on the camera position
    cameraMatrix = renderer.camera.viewMatrix;
    cameraProjection = renderer.camera.projectionMatrix();
    cameraPosition = renderer.camera.position;
    fwd = inverse(cameraMatrix) * glm::vec4(0, 0, 1, 0);
    right = inverse(cameraMatrix) * glm::vec4(1, 0, 0, 0);
    up = inverse(cameraMatrix) * glm::vec4(0, 1, 0, 0);
}

void Scene4::onGUI() {
    ImGui::SliderFloat("DeltaTime", &dt, 0.001f, 0.1f, "%.3f", ImGuiSliderFlags_Logarithmic);
    ImGui::SliderInt("Number", &n, 1, 10, "%d", ImGuiSliderFlags_AlwaysClamp);
    auto reinit = ImGui::Button("Reinitialize");
    if (reinit)
        init();
}

void Scene4::simulateStep() {

    // apply gravity to each box
    for (size_t i = 0; i < system.boxes.size(); i++) {
        Box& box = system.boxes[i];
        system.applyForce(i, glm::vec3(0, 0, -9.81f) * box.mass, box.center_of_mass);
    }
    
    // compute Euler step
    system.eulerStep(dt);

}

} // namespace ex2