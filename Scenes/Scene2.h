#include "Scene.h"
#include <glm/gtx/quaternion.hpp>

class Scene2 : public Scene
{
    float timeStep = 0.01f;

    RigidBody box;

    // External force
    Force extF {
        glm::vec3(0.3f, 0.5f, 0.25f),
        glm::vec3(1.f,1.f,0.f),
    };

    float addForce = 2.f;

    
    virtual void init() override;
    virtual void onDraw(Renderer &renderer) override;
    virtual void simulateStep() override;
    virtual void onGUI() override;
  
};