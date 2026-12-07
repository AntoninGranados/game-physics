#pragma once
#include "../Scene.h"

#include <glm/glm.hpp>

#include "RigidBody.h"

class Renderer;
class Colormap;

namespace ex2 {

class Scene3 : public Scene {
public:
    virtual void init() override;
    virtual void onDraw(Renderer &renderer) override;
    virtual void onGUI() override;
    virtual void simulateStep() override;

private:
    // Box boxA = Box(1.0, glm::vec3(0.5, 2.0, 0.5));
    // Box boxB = Box(1.0, glm::vec3(0.5, 0.5, 2.0));
    Box boxA = Box(1.0, glm::vec3(1.0));
    Box boxB = Box(1.0, glm::vec3(1.0));

    float dt = 0.01f;

    float appTime = 0.0f;
    float simTime = 0.0f;

    float force = 20.0f;
    bool intersectBox(glm::vec3 rayOrigin, glm::vec3 rayDir, const Box& body, glm::vec3& hitPoint);

    float restitution = 0.5f;
    float friction = 0.0f;
};

} // namespace ex2
