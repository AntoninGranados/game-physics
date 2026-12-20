#pragma once
#include "../Scene.h"

#include <glm/glm.hpp>

#include "Domain.h"

namespace ex3 {

class Scene1 : public Scene {
public:
    virtual void init() override;
    virtual void onDraw(Renderer &renderer) override;
    virtual void onGUI() override;
    virtual void simulateStep() override;

private:
    float dt = 0.1f;
    std::vector<std::vector<float>> T0 = {
        { 6, 5, 1,-1,-2,-1 },
        { 4, 3, 0,-1,-3,-1 },
        { 3, 2,-1,-2,-4,-2 }
    };
    Domain domain = Domain(Extent2D{{{0, 2}, {0, 4}}}, 0.1f);
};

} // namespace ex3
