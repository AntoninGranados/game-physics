#include "Scene.h"
#include <glm/gtx/quaternion.hpp>


class Scene1 : public Scene
{
    TempField field;

    void init() override;
    void onDraw(Renderer &renderer) override;
};