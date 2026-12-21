#include "Scene2.h"
#include <glm/gtx/quaternion.hpp>
#include <imgui.h>


void Scene2::init() {
    field.domain = Domain{
        glm::vec2(0.f,1.f),
        glm::vec2(0.f,1.f),
    };
    field.freedom = glm::vec2(16,16);
    randomNoise(field, 3);
}

void Scene2::simulateStep() {
    explicitDiscr(field, timeStep, diff);
}

void Scene2::onDraw(Renderer &renderer) {
    drawField(renderer, field);
}

void Scene2::onGUI() {
    ImGui::SliderFloat("Time step", &timeStep, 0.f, 5.f);
    ImGui::SliderFloat("Diffusivity", &diff, 0.f, 5.f);
}