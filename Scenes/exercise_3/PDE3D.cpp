#include "PDE3D.h"
#include "util/pcgsolver.h"

namespace ex3 {

void PDE3D::initializeTemperature(std::vector<std::vector<std::vector<float>>> initialT) {

    // clear the old temperature arrays
    for (int i = 0; i < T.size(); i++) {
        for (int j = 0; j < T[0].size(); j++) {
            T[i][j].clear();
            newT[i][j].clear();
        }
        T[i].clear();
        newT[i].clear();
    }
    T.clear();
    newT.clear();

    // fill the temperature arrays with the initial state given
    T = initialT;
    newT = initialT;
}

void PDE3D::updateT() {
    for (int i = 0; i < T.size(); i++) {
        for (int j = 0; j < T[0].size(); j++) {
            for (int k = 0; k < T[0][0].size(); k++) {
                T[i][j][k] = newT[i][j][k];
            }
        }
    }
}

float PDE3D::singleExplicitEuler(int i, int j, int k) {
    float dx = width / (T.size() - 1);
    float dy = height / (T[0].size() - 1);
    float dz = depth / (T[0][0].size() - 1);
    return dt * diffusivity * (
        (T[i + 1][j][k] - 2 * T[i][j][k] + T[i - 1][j][k]) / (dx * dx) +
        (T[i][j + 1][k] - 2 * T[i][j][k] + T[i][j - 1][k]) / (dy * dy) +
        (T[i][j][k + 1] - 2 * T[i][j][k] + T[i][j][k - 1]) / (dz * dz))
        + T[i][j][k];
}

void PDE3D::explicitEuler() {

    // compute explicit Euler for each tile except the border
    for (int i = 1; i < T.size() - 1; i++) {
        for (int j = 1; j < T[0].size() - 1; j++) {
            for (int k = 1; k < T[0][0].size() - 1; k++) {
                newT[i][j][k] = singleExplicitEuler(i, j, k);
            }
        }
    }

    // update the temperatures from t to t + 1
    updateT();
}

void PDE3D::implicitEuler() {

    float dx = width / (T.size() - 1);
    float dy = height / (T[0].size() - 1);
    float dz = depth / (T[0][0].size() - 1);
    int system_size = T.size() * T[0].size() * T[0][0].size();

    // sparse matrix using the util/pcgsolver.h files
    SparseMatrixf matrix(system_size);
    std::vector<float> rhs(system_size);
    std::vector<float> solution(system_size);

    // function to compute index from 2D to 1D
    int N = T[0].size();
    int M = T[0][0].size();
    auto index = [N, M](int i, int j, int k) {
        return (i * N + j) * M + k;
    };

    // linear system of equations
    for (int i = 1; i < T.size() - 1; i++) {
        for (int j = 1; j < T[0].size() - 1; j++) {
            for (int k = 1; k < T[0][0].size() - 1; k++) {
                rhs[index(i, j, k)] = T[i][j][k];
                matrix.set_element(index(i, j, k), index(i, j, k), 1.0f + 2.0f * diffusivity * dt * (1 / (dx * dx) + 1 / (dy * dy) + 1 / (dz * dz)));
                matrix.set_element(index(i, j, k), index(i - 1, j, k), - diffusivity * dt / (dx * dx));
                matrix.set_element(index(i, j, k), index(i + 1, j, k), - diffusivity * dt / (dx * dx));
                matrix.set_element(index(i, j, k), index(i, j - 1, k), - diffusivity * dt / (dy * dy));
                matrix.set_element(index(i, j, k), index(i, j + 1, k), - diffusivity * dt / (dy * dy));
                matrix.set_element(index(i, j, k), index(i, j, k - 1), - diffusivity * dt / (dz * dz));
                matrix.set_element(index(i, j, k), index(i, j, k + 1), - diffusivity * dt / (dz * dz));
            }
    }
    }

    // solve the system
    SparsePCGSolver<float> solver;
    solver.set_solver_parameters(1e-6f, 1000);
    float residual = 0.0f;
    int iterations = 0;
    bool success = solver.solve(matrix, rhs, solution, residual, iterations, 2);
    if (success) {
        for (int i = 1; i < T.size() - 1; i++) {
            for (int j = 1; j < T[0].size() - 1; j++) {
                for (int k = 1; k < T[0][0].size() - 1; k++) {
                    newT[i][j][k] = solution[index(i, j, k)];
                }
            }
        }
    }

    // update the temperatures from t to t + 1
    updateT();
}

void PDE3D::printSingleExplicitEuler(int i, int j, int k) {
    std::cout << "Single explicit step at (" << i << ", " << j << ", " << k << "):" << std::endl;
    std::cout << "  Before: " << T[i][j][k] << std::endl;
    std::cout << "  After: " << singleExplicitEuler(i, j, k) << std::endl << std::endl;
}

void PDE3D::drawTemperature(Renderer& renderer) {

    float cube_width = width / (T.size() - 2);
    float cube_length = height / (T[0].size() - 2);
    float cube_depth = depth / (T[0][0].size() - 2);

    float maxT = 1.0f;
    float minT = 0.0f;

    // draw each cell of T as a vertical box
    for (int i = 0; i < T.size(); i++) {
        for (int j = 0; j < T[0].size(); j++) {
            for (int k = 0; k < T[0][0].size(); k++) {
    
                float alpha = (glm::min(glm::max(T[i][j][k], minT), maxT) - minT) / (maxT - minT);
    
                renderer.drawCube(
                    glm::vec3((i - 0.5f) * cube_width - (width / 2.0f), (j - 0.5f) * cube_length - (height / 2.0f), (k - 0.5f) * cube_depth - (depth / 2.0f)),
                    glm::vec3(0),
                    glm::vec3(cube_width * 0.9f, cube_length * 0.9f, cube_depth * 0.9f),
                    glm::vec4(1, 0, 0, alpha)
                );
            }

        }
    }
}

void PDE3D::addHeat(float x, float y, float z, float heat) {

    float cube_width = width / (T.size() - 2);
    float cube_length = height / (T[0].size() - 2);
    float cube_depth = depth / (T[0][0].size() - 2);

    int i = (x + (width / 2.0f)) / cube_width + 0.5f;
    int j = (y + (height / 2.0f)) / cube_length + 0.5f;
    int k = (z + (depth / 2.0f)) / cube_depth + 0.5f;

    if (i >= 0 && i < T.size() && j >= 0 && j < T[0].size() && k >= 0 && k < T[0][0].size()) {
        T[i][j][k] += heat;
    }
}

}