#pragma once
#include "../Scene.h"

#include <glm/glm.hpp>

#include "RigidBody.h"

class Renderer;
class Colormap;

namespace ex2 {

class Scene2 : public Scene {
public:
    virtual void init() override;
    virtual void onDraw(Renderer &renderer) override;
    virtual void onGUI() override;
    virtual void simulateStep() override;

private:
    Box box = Box(2.0, glm::vec3(1.0, 0.6, 0.6));

    float dt = 0.01;

    float appTime = 0.0f;
    float simTime = 0.0f;

    float force = 20.0f;
    bool intersectBox(glm::vec3 rayOrigin, glm::vec3 rayDir, const Box& body, glm::vec3& hitPoint);
};

} // namespace ex2
