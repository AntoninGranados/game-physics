#include "Scene3.h"

#include <imgui.h>

#include "glm/geometric.hpp"

namespace ex2 {

void Scene3::init() {
    /*
    boxA.setPos(glm::vec3(-1,-0.25,-0.25));
    boxA.setLinearVel(glm::vec3( 1, 0, 0));

    boxB.setPos(glm::vec3( 1, 0.25, 0.25));
    boxB.setLinearVel(glm::vec3(-1, 0, 0));
    */

    boxA.setPos(glm::vec3(-1, 0, 0));
    boxA.setLinearVel(glm::vec3(1, 0, 0));

    boxB.setPos(glm::vec3(1, 0.2f, 0));
    boxB.setRot(glm::rotation(glm::normalize(glm::vec3(1)), glm::vec3(1, 0, 0)));
    boxB.setLinearVel(glm::vec3(-1, 0, 0));
}

void Scene3::onDraw(Renderer& renderer) {
    renderer.drawWireCube(glm::vec3(0), glm::vec3(5), glm::vec3(1));

    boxA.draw(renderer);
    boxB.draw(renderer);

    if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
        glm::vec3 direction = getMouseDirection(renderer.camera);

        glm::vec3 hitA;
        bool foundA = boxA.intersect(renderer.camera.position, direction, hitA);

        glm::vec3 hitB;
        bool foundB = boxB.intersect(renderer.camera.position, direction, hitB);

        if (foundA && foundB) {
            float dA = glm::distance(renderer.camera.position, hitA);
            float dB = glm::distance(renderer.camera.position, hitB);
            if (dA < dB) boxA.applyForceAt(force * direction, hitA - boxA.getPos());
            else boxB.applyForceAt(force * direction, hitB - boxB.getPos());
        } else if (foundA) {
            boxA.applyForceAt(force * direction, hitA - boxA.getPos());
        } else if (foundB) {
            boxB.applyForceAt(force * direction, hitB - boxB.getPos());
        }

    }
}

void Scene3::onGUI() {
    ImGui::Text("Right click on a boxA to \'punch\' it");
    ImGui::Separator();

    ImGui::SliderFloat("dt", &dt, 0.0f, 1.0f, "%.4f", ImGuiSliderFlags_Logarithmic);
    ImGui::SliderFloat("punch force", &force, 0.0f, 50.0f);
    ImGui::SliderFloat("restitution", &restitution, 0.0f, 1.0f);
    ImGui::SliderFloat("friction", &friction, 0.0f, 10.0f);
}

void Scene3::simulateStep() {
    appTime += ImGui::GetIO().DeltaTime;

    const int MAX_ITER = 1000;
    int iter = 0;

    while (iter < MAX_ITER && appTime > simTime) {
        resolveCollision(restitution, friction, boxA, boxB);
        boxA.integrate(dt);
        boxB.integrate(dt);

        simTime += dt;
        iter++;
    }
}

} // namespace ex2

