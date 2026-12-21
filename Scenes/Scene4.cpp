#include "Scene4.h"
#include <imgui.h>

void Scene4::init() {
    field.domain = Domain{
        glm::vec2(0.f,width),
        glm::vec2(0.f,height),
    };
    field.freedom = glm::vec2(m,n);
    randomNoise(field, 3);
}

void Scene4::simulateStep() {
    if(method==0) {
        explicitDiscr(field, timeStep, diff);
    }
    else {
        implicitDiscr(field, timeStep, diff);
    }
}

void Scene4::onDraw(Renderer &renderer) {
    drawField(renderer, field);
}

void Scene4::onGUI() {
    ImGui::SliderFloat("Time step", &timeStep, 0.f, 5.f);
    ImGui::SliderFloat("Diffusivity", &diff, 0.f, 5.f);
    ImGui::SliderInt("n", &n, 1, 100);
    ImGui::SliderInt("m", &m, 1, 100);
    ImGui::SliderFloat("Width", &width, 0.1f, 10.f);
    ImGui::SliderFloat("Height", &height, 0.1f, 10.f);

    auto creates = ImGui::Button("New field");
    if(creates) {
        newField();
    }

    ImGui::RadioButton("Explicit method", &method, 0);
    ImGui::RadioButton("Implicit method", &method, 1);

}

void Scene4::newField() {
    field.domain = Domain{
        glm::vec2(0.f,width),
        glm::vec2(0.f,height),
    };
    field.freedom = glm::vec2(m,n);
    randomNoise(field, 3);
}