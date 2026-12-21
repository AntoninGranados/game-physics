#pragma once
#include "../Scene.h"
#include "Rigidbodies.h"

class Renderer;

namespace ex2 {

class Scene1 : public Scene {

    Rigidbodies system;

    virtual void init() override;
    virtual void onDraw(Renderer& renderer) override;
    virtual void onGUI() override;
    virtual void simulateStep() override;
};

} // namespace ex2
