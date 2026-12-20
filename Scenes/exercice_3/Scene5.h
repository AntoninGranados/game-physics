#pragma once
#include "../Scene.h"

#include <glm/glm.hpp>

#include "Domain.h"

class Colormap;

namespace ex3 {

class Scene5 : public Scene {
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
    std::array<float, 2> x = {-0.5f, 0.5f}, y = {-0.5f, 0.5f}, z = {-0.5f, 0.5f};
    int n = 10, m = 10, p = 10;

    SimulationMethod method = EXPLICIT;
    InitializationShape shape = NOISE;

    Domain domain = Domain(Extent3D{{x, y, z}}, 0.1f);

    // Rendering
    float hideBelow = 0.5f;

    // Interaction
    float radius = 0.15f;
    float temperature = 5.0f;
};

} // namespace ex3
