#include "Scene.h"
#include <glm/gtx/quaternion.hpp>

class Scene2 : public Scene
{
    TempField field;

    float timeStep = 0.01f;
    float diff = 0.1f;

    void init() override;
    void simulateStep() override;
    void onDraw(Renderer &renderer) override;
    void onGUI() override;
};