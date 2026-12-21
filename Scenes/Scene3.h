#include "Scene.h"

class Scene3 : public Scene
{
    TempField field;

    float timeStep = 0.01f;
    float diff = 0.1f;

    void init() override;
    void simulateStep() override;
    void onDraw(Renderer &renderer) override;
    void onGUI() override;
};