#include "Scene3.h"

#include <imgui.h>

namespace ex3 {

void Scene3::init() {
    domain.initGrid(N, N, shape);
}

void Scene3::onDraw(Renderer& renderer) {
    float ar = renderer.camera.aspectRatio();
    renderer.drawImage(
        domain.getGrid(), N, N,
        -2, 2, Colormap("bwr"),
        {0, 0}, {1.0/ar, 1.0}
    );
}

void Scene3::onGUI() {
    ImGui::SliderFloat("dt", &dt, 0.0f, 0.1f, "%.4f", ImGuiSliderFlags_Logarithmic);
    if (ImGui::SliderFloat("nu", &nu, 0.0f, 1.0f)) {
        domain.setNu(nu);
    }

    ImGui::SeparatorText("Domain");
    const char* items[] = { "Empty", "Noise", "Blob", "Sine" };
    ImGui::Combo("Initialization", (int*)&shape, items, IM_ARRAYSIZE(items));
    if (ImGui::SliderInt("Width", &N, 1, 64) || ImGui::Button("Init")) {
        domain.initGrid(N, N, shape);
    }
}

void Scene3::simulateStep() {
    appTime += ImGui::GetIO().DeltaTime;

    const int MAX_ITER = 50;
    int iter = 0;

    while (iter < MAX_ITER && appTime > simTime) {
        domain.step(IMPLICIT, dt);
        simTime += dt;
        iter++;
    }
}

} // namespace ex3

