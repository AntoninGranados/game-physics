#include "Scene.h"

class Scene3 : public Scene
{
    float timeStep = 0.01f;
    float c = 0.f;

    RigidBody box1;
    RigidBody box2;
    
    virtual void init() override;
    virtual void onDraw(Renderer &renderer) override;
    virtual void simulateStep() override;
    virtual void onGUI() override;
};