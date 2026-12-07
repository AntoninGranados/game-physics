#include "Scene2.h"

#include <imgui.h>

namespace ex2 {

void Scene2::init() {
    box.setPos(glm::vec3(0));
    box.setRot(glm::quat(glm::radians(glm::vec3(0, 0, 90))));

    box.applyForceAt(glm::vec3(1, 1, 0), glm::vec3(0.3, 0.5, 0.25) - box.getPos());
}

void Scene2::onDraw(Renderer& renderer) {
    renderer.drawWireCube(glm::vec3(0), glm::vec3(5), glm::vec3(1));
    renderer.drawCube(box.getPos(), box.getRot(), box.getExtent(), glm::vec4(1, 0, 1, 1));

    if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
        glm::vec3 direction = getMouseDirection(renderer.camera);

        glm::vec3 hitPoint;
        if (box.intersect(renderer.camera.position, direction, hitPoint)) {
            box.applyForceAt(force * direction, hitPoint - box.getPos());
        }
    }
}

void Scene2::onGUI() {
    ImGui::Text("Right click on the box to \'punch\' it");
    ImGui::Separator();

    ImGui::SliderFloat("dt", &dt, 0.0f, 1.0f, "%.4f", ImGuiSliderFlags_Logarithmic);
    ImGui::SliderFloat("punch force", &force, 0.0f, 50.0f);
}

void Scene2::simulateStep() {
    appTime += ImGui::GetIO().DeltaTime;

    const int MAX_ITER = 1000;
    int iter = 0;

    while (iter < MAX_ITER && appTime > simTime) {
        box.integrate(dt);
        simTime += dt;
        iter++;
    }
}

} // namespace ex2

