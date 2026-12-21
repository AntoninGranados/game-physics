#pragma once
#include "Renderer.h"

namespace ex3 {

struct PDE {

    float width = 1.0f;
    float height = 1.0f;

    std::vector<std::vector<float>> T;
    std::vector<std::vector<float>> newT;

    float dt = 0.1f;
    float diffusivity = 0.1f;

    void initializeTemperature(std::vector<std::vector<float>> initialT);
    void updateT();
    float singleExplicitEuler(int i, int j);
    void explicitEuler();
    void implicitEuler();
    void printSingleExplicitEuler(int i, int j);
    void drawTemperature(Renderer& renderer, float depth);
    void addHeat(float x, float y, float heat);
};

}