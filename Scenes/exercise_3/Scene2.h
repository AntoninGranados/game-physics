#pragma once
#include "../Scene.h"
#include "PDE.h"

class Renderer;

namespace ex3 {

class Scene2 : public Scene {

    PDE pde;
    float scale = 0.1f;

    virtual void init() override;
    virtual void onDraw(Renderer& renderer) override;
    virtual void onGUI() override;
    virtual void simulateStep() override;
};

} // namespace ex3
