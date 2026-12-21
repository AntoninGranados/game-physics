#include "Domain.h"

namespace ex3 {

void Domain::setT0(Grid3D T0) {
    m = T0.size();
    n = T0[0].size();
    p = T0[0][0].size();
    T = std::vector<float>(m*n*p);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            for (int k = 0; k < p; k++)
                T[getId(i, j, k)] = T0[i][j][k];

    dx = (extent[0][1] - extent[0][0]) / (m + 1);
    dy = (extent[1][1] - extent[1][0]) / (n + 1);
    dz = (extent[2][1] - extent[2][0]) / (p + 1);

    idxdx = 1 / dx / dx;
    idydy = 1 / dy / dy;
    idzdz = p == 1 ? 0 : 1 / dz / dz;
}

void Domain::setT0(Grid2D T0) {
    Grid3D T3(T0.size());
    for (size_t i = 0; i < T0.size(); i++) {
        T3[i].resize(T0[i].size());
        for (size_t j = 0; j < T0[i].size(); j++) T3[i][j] = { T0[i][j] };
    }
    setT0(std::move(T3));
}

void Domain::initGrid(int m_, int n_, int p_, InitializationShape shape) {
    m = m_; n = n_; p = p_;
    T = std::vector<float>(m*n*p);

    dx = (extent[0][1] - extent[0][0]) / (m + 1);
    dy = (extent[1][1] - extent[1][0]) / (n + 1);
    dz = (extent[2][1] - extent[2][0]) / (p + 1);

    idxdx = 1 / dx / dx;
    idydy = 1 / dy / dy;
    idzdz = p == 1 ? 0 : 1 / dz / dz;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < p; k++) {
                int id = getId(i, j, k);
                switch (shape) {
                    case EMPTY:
                        T[id] = 0;
                        break;
                    case NOISE:
                        T[id] = noise(engine) * 8;
                        break;
                    case BLOB: {
                        float x = dx * (i - (m - 1) * 0.5);
                        float y = dy * (j - (n - 1) * 0.5);
                        float z = dz * (k - (p - 1) * 0.5);

                        const float sigma = 0.1;
                        T[id] = std::exp(-(x*x + y*y + z*z) / (sigma * sigma)) * 8;
                        break;
                    }
                    case SINE: {
                        const float freq = 1.5f;
                        T[id] = std::sin(dx * (i+1) * freq * 2.0 * 3.1415926) * 8;
                        break;
                    }
                }
            }
        }
    }
}

void Domain::step(SimulationMethod method, float dt) {
    switch (method) {
        case EXPLICIT: explicitStep(dt); break;
        case IMPLICIT: implicitStep(dt); break;
    }
}

void Domain::explicitStep(float dt) {
    std::vector<float> newT(m*n*p);

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < p; k++) {
                float T = getT(i, j, k);

                float vx = getT(i+1, j, k) - 2*T + getT(i-1, j, k);
                vx *= idxdx;

                float vy = getT(i, j+1, k) - 2*T + getT(i, j-1, k);
                vy *= idydy;

                float vz = getT(i, j, k+1) - 2*T + getT(i, j, k-1);
                vz *= idzdz;

                newT[getId(i, j, k)] = T + dt * nu * (vx + vy + vz);
            }
        }
    }

    T = newT;
}

void Domain::implicitStep(float dt) {
    SparsePCGSolver<float> solver;

    fillSparseMatrix(dt);
    std::vector<float> newT = T;

    float residual; int iterations;
    solver.solve(A, T, newT, residual, iterations);

    T = newT;
}

float Domain::getT(int i, int j, int k) {
    int id = getId(i, j, k);
    if (id < 0) return 0.0f;
    return T[id];
}

void Domain::setT(int i, int j, int k, float temp) {
    int id = getId(i, j, k);
    if (id >= 0) T[id] = temp;
}

int Domain::getId(int i, int j, int k) {
    if (i < 0 || i >= m) return -1;
    if (j < 0 || j >= n) return -1;
    if (k < 0 || k >= p) return -1;
    return i + m * (j + n*k);
}

void Domain::fillSparseMatrix(float dt) {
    A.zero();
    A.resize(m*n*p);

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < p; k++) {
                int id0 = getId(i, j, k);
                A.set_element(id0, id0, 1 + dt * nu * (2 * idxdx + 2 * idydy + 2 * idzdz));

                int id;
                for (int d : { -1, 1 }) {
                    id = getId(i+d, j, k);
                    if (id >= 0) A.set_element(id0, id, - dt * nu * idxdx);

                    id = getId(i, j+d, k);
                    if (id >= 0) A.set_element(id0, id, - dt * nu * idydy);

                    id = getId(i, j, k+d);
                    if (id >= 0) A.set_element(id0, id, - dt * nu * idzdz);
                }
            }
        }
    }
}

}

