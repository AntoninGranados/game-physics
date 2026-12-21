#include "Scene1.h"
#include <glm/gtx/quaternion.hpp>

void Scene1::init() {
    field.domain = Domain{
        glm::vec2(0.f,2.f),
        glm::vec2(0.f,4.f),
    };
    field.freedom = glm::vec2(3,6);
    field.mat.push_back(std::vector<float>(field.freedom.y+2, 0.f));
    field.mat.push_back({0.f, 6.f, 5.f, 1.f, -1.f, -2.f, -1.f, 0.f});
    field.mat.push_back({0.f, 4.f, 3.f, 0.f, -1.f, -3.f, -1.f, 0.f});
    field.mat.push_back({0.f, 3.f, 2.f, -1.f, -2.f, -4.f, -2.f, 0.f});
    field.mat.push_back(std::vector<float>(field.freedom.y+2, 0.f));

    explicitDiscr(field, timeStep, diff);

    std::cout << "T[1][3] = " << field.mat[2][4] << std::endl;
    std::cout << "T[0][3] = " << field.mat[1][4] << std::endl;
    std::cout << "T[0][5] = " << field.mat[1][6] << std::endl;

}

void Scene1::onDraw(Renderer &renderer) {
    drawField(renderer, field);
}