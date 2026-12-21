#include "Scene3.h"
#include <glm/gtx/quaternion.hpp>
#include <imgui.h>

void Scene3::init() {
    field.domain = Domain{
        glm::vec2(0.f,1.f),
        glm::vec2(0.f,1.f),
    };
    field.freedom = glm::vec2(16,16);
    randomNoise(field, 3);

}

void Scene3::simulateStep() {
    implicitDiscr(field, timeStep, diff);
}

void Scene3::onDraw(Renderer &renderer) {
    drawField(renderer, field);
}

void Scene3::onGUI() {
    ImGui::SliderFloat("Time step", &timeStep, 0.f, 5.f);
    ImGui::SliderFloat("Diffusivity", &diff, 0.f, 5.f);
}