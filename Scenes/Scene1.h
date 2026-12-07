#include "Scene.h"
#include <glm/gtx/quaternion.hpp>


class Scene1 : public Scene
{
    float step = 2.f;

    RigidBody box;
    
    virtual void init() override;
};