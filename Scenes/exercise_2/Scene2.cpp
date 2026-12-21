#include "Scene2.h"
#include <iostream>
#include <imgui.h>

namespace ex2 {

void Scene2::init() {

    // add the exercise's box to the scene
    Box box;
    box.center_of_mass = glm::vec3(0, 0, 0);
    box.orientation = glm::quat(sqrt(0.5f), 0, 0, sqrt(0.5f));
    box.linear_velocity = glm::vec3(0, 0, 0);
    box.angular_velocity = glm::vec3(0, 0, 0);
    box.width = 1.0f;
    box.height = 0.6f;
    box.depth = 0.5f;
    box.mass = 2.0f;
    system.addBox(box);

    // apply the force to the box
    system.applyForce(0, glm::vec3(1, 1, 0), glm::vec3(0.3, 0.5, 0.25));
}

void Scene2::onDraw(Renderer& renderer) {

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

void Scene2::onGUI() {
    ImGui::SliderFloat("DeltaTime", &dt, 0.001f, 0.1f, "%.3f", ImGuiSliderFlags_Logarithmic);
}

void Scene2::simulateStep() {

    // compute Euler step
    system.eulerStep(dt);

    // handle mouse input
    if (ImGui::IsMouseReleased(ImGuiMouseButton_Right)) {
        glm::vec2 mouse = glm::vec2(ImGui::GetMousePos().x, ImGui::GetMousePos().y);
        glm::vec2 size = glm::vec2(ImGui::GetIO().DisplaySize.x, ImGui::GetIO().DisplaySize.y);
        glm::vec2 normalized = 2.0f * mouse / size - glm::vec2(1.0f);

        glm::mat4 inverse = glm::inverse(projectionMatrix * cameraMatrix);
        glm::vec4 world = inverse * glm::vec4(-normalized.x, normalized.y, 1.0f, 1.0f);
        glm::vec3 ray_direction = glm::normalize(cameraPosition - glm::vec3(world));

        glm::vec3 world_position = cameraPosition + ray_direction * 10.0f;

        system.applyForce(0, ray_direction * 10.0f, world_position);
    }
}

} // namespace ex2