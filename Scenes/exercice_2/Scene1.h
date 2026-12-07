#pragma once
#include "../Scene.h"

#include <glm/glm.hpp>

#include "RigidBody.h"

class Renderer;
class Colormap;

namespace ex2 {

class Scene1 : public Scene {
public:
    virtual void init() override;
    virtual void onDraw(Renderer &renderer) override;
    virtual void onGUI() override;
    virtual void simulateStep() override;

private:
    Box box0 = Box(2.0, glm::vec3(1.0, 0.6, 0.5));
    Box box = box0;

    const float dt = 2.0;

    glm::vec3 xi_0 = glm::vec3(-0.3, -0.5, -0.25), vi_0;
    glm::vec3 xi, vi;
};

} // namespace ex2
