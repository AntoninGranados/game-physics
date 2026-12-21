#pragma once
#include "../Scene.h"
#include "PDE3D.h"

class Renderer;

namespace ex3 {

class Scene5 : public Scene {

    PDE3D pde;

    float scale = 0.05f;
    float heat = 10.0f;
    int size_x = 16;
    int size_y = 16;
    int size_z = 16;
    int method = 0;
    bool pause = false;

    glm::mat4 camera_matrix;
    glm::mat4 projection_matrix;

    virtual void init() override;
    virtual void onDraw(Renderer& renderer) override;
    virtual void onGUI() override;
    virtual void simulateStep() override;
};

} // namespace ex3
