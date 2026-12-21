#include "Scene.h"
#include <glm/gtx/quaternion.hpp>
#include <random>
    

class Scene4 : public Scene
{
    TempField field;

    float timeStep = 0.01f;
    float diff = 0.1f;
    int n = 16;
    int m = 16;
    float width = 1.f;
    float height = 1.f;

    // 0 for explicit, 1 for implicit
    int method = 0;

    void init() override;
    void simulateStep() override;
    void onDraw(Renderer &renderer) override;
    void onGUI() override;
    // Creates new field with modified dimensions and resolution
    void newField();
};