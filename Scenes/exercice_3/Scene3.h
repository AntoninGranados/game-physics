#pragma once
#include "../Scene.h"

#include <glm/glm.hpp>

#include "Domain.h"

class Colormap;

namespace ex3 {

class Scene3 : public Scene {
public:
    virtual void init() override;
    virtual void onDraw(Renderer &renderer) override;
    virtual void onGUI() override;
    virtual void simulateStep() override;

private:
    float dt = 0.01f;
    float appTime = 0.0f;
    float simTime = 0.0f;

    float nu = 0.1f;
    int N = 16;
    InitializationShape shape = NOISE;
    Domain domain = Domain(Extent2D{{{0, 1}, {0, 1}}}, 0.1f);

    Colormap cmap = Colormap("bwr");
};

} // namespace ex3
