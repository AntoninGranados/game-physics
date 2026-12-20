#pragma once

#include <random>
#include <vector>
#include <array>

#include "util/pcgsolver.h"

namespace ex3 {

using Extent2D = std::array<std::array<float, 2>, 2>;
using Extent3D = std::array<std::array<float, 2>, 3>;
using Grid2D = std::vector<std::vector<float>>;
using Grid3D = std::vector<std::vector<std::vector<float>>>;

enum InitializationShape: int {
    EMPTY,
    NOISE,
    BLOB,
    SINE,
};

enum SimulationMethod: int {
    EXPLICIT,
    IMPLICIT,
};

class Domain {
public:
    Domain(Extent3D extent, float nu): extent(extent), nu(nu) {}
    Domain(Extent2D extent, float nu): Domain(Extent3D{{extent[0], extent[1], {0.0, 0.0}}}, nu) {}

    void initGrid(int m, int n, int p, InitializationShape shape=EMPTY);
    void initGrid(int m, int n, InitializationShape shape=EMPTY) { initGrid(m, n, 1, shape); }

    void setT0(Grid3D T0);
    void setT0(Grid2D T0);

    void setNu(float nu_) { nu = nu_; }

    void step(SimulationMethod method, float dt);

    const std::vector<float>& getGrid() { return T; }

    float getT(int i, int j, int k);
    float getT(int i, int j) { return getT(i, j, 0); }

    void setT(int i, int j, int k, float temp);
    void setT(int i, int j, float temp) { setT(i, j, 0, temp); }

private:
    void explicitStep(float dt);
    void implicitStep(float dt);

    int getId(int i, int j, int k);
    int getId(int i, int j) { return getId(i, j, 0); }

    void fillSparseMatrix(float dt);

    std::vector<float> T;

    Extent3D extent;
    int m, n, p;
    float dx, dy, dz;
    float idxdx, idydy, idzdz;   // 1 / d^2
    float nu;

    std::mt19937 engine{std::random_device{}()};
    std::normal_distribution<double> noise{0.0, 1.0};

    SparseMatrix<float> A;
};

} // ex3
