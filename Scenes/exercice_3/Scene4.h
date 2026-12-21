#pragma once
#include "../Scene.h"

#include <glm/glm.hpp>

#include "Domain.h"

class Colormap;

namespace ex3 {

class Scene4 : public Scene {
public:
    virtual void init() override;
    virtual void onDraw(Renderer &renderer) override;
    virtual void onGUI() override;
    virtual void simulateStep() override;

private:
    Colormap cmap = Colormap("bwr");

    // Simulation
    float dt = 0.001f;
    float appTime = 0.0f;
    float simTime = 0.0f;

    float nu = 0.1f;

    // Domain
    std::array<float, 2> x = {0, 1}, y = {0, 1};
    int n = 16, m = 16;

    SimulationMethod method = EXPLICIT;
    InitializationShape shape = NOISE;

    Domain domain = Domain(Extent2D{{x, y}}, 0.1f);

    // Interaction
    float radius = 0.05f;
    float temperature = 10.0f;
};

} // namespace ex3
