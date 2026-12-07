#pragma once
#include "../Scene.h"

#include <glm/glm.hpp>

#include "RigidBody.h"

class Renderer;
class Colormap;

namespace ex2 {

class Scene4 : public Scene {
public:
    virtual void init() override;
    virtual void onDraw(Renderer &renderer) override;
    virtual void onGUI() override;
    virtual void simulateStep() override;

private:
    std::vector<std::unique_ptr<RigidBody>> bodies;

    float dt = 5e-4f;

    bool useLeapFrog = true;

    float appTime = 0.0f;
    float simTime = 0.0f;

    float force = 20.0f;
    bool intersectBox(glm::vec3 rayOrigin, glm::vec3 rayDir, const Box& body, glm::vec3& hitPoint);

    RigidBody* grabbed = nullptr;
    glm::vec3 grabLocal = glm::vec3(0);
    float grabDepth = 0.0f;
    glm::vec3 grabTarget = glm::vec3(0);
    float dragStiffness = 50.0f;
    float dragDamping = 5.0f;

    float restitution = 0.5f;
    float friction = 0.2f;

    glm::vec3 gravity = glm::vec3(0.0, 0.0, -9.81);
};

} // namespace ex2
