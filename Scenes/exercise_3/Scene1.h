#pragma once
#include "../Scene.h"
#include "PDE.h"

class Renderer;

namespace ex3 {

class Scene1 : public Scene {

    PDE pde;

    virtual void init() override;
    virtual void onDraw(Renderer& renderer) override;
    virtual void onGUI() override;
    virtual void simulateStep() override;
};

} // namespace ex3
