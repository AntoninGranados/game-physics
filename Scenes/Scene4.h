#include "Scene.h"
#include <glm/gtx/quaternion.hpp>
#include <random>
    

class Scene4 : public Scene
{
    float timeStep = 0.01f;
    float c = 0.f;
    float addForce = 10.f;

    // Rigid bodies
    int nb = 4;
    std::vector<RigidBody> boxes;

    // Initial values
    glm::vec3 dim = glm::vec3(1.f, 1.f, 1.f);
    float mass = 2.f;
    glm::quat initRot = glm::normalize(glm::quat(1.f/sqrt(2.f), 1.f/sqrt(2.f), 0.f, 1.f/sqrt(2.f)));
    glm::vec3 linVel = glm::vec3(0.f);
    glm::vec3 angVel = glm::vec3(0.f);

    // Floor
    float floorHeight = -2.5f;
    float scale = 10.f;
    Body floor = Body{
        glm::vec3(0.f,0.f, floorHeight-scale/2.f),
        glm::vec3(scale),
        glm::quat(1.f, 0.f, 0.f, 0.f),
    };

    virtual void init() override;
    virtual void onDraw(Renderer &renderer) override;
    virtual void simulateStep() override;
    virtual void onGUI() override;

    Force GravityForce(RigidBody rb);
};