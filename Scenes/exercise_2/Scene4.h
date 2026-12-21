#pragma once
#include "../Scene.h"
#include "Rigidbodies.h"

class Renderer;

namespace ex2 {

class Scene4 : public Scene {

    glm::mat4 cameraMatrix = glm::mat4(1);
    glm::mat4 projectionMatrix = glm::mat4(1);
    glm::mat4 cameraProjection = glm::mat4(1);
    glm::vec3 cameraPosition = glm::vec3(0, 0, 0);
    glm::vec3 fwd = glm::vec3(1, 0, 0);
    glm::vec3 right = glm::vec3(0, 1, 0);
    glm::vec3 up = glm::vec3(0, 0, 1);

    Rigidbodies system;
    float dt = 0.01f;
    int n = 5;

    virtual void init() override;
    virtual void onDraw(Renderer& renderer) override;
    virtual void onGUI() override;
    virtual void simulateStep() override;
};

} // namespace ex2
