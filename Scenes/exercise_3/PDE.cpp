#include "PDE.h"
#include "util/pcgsolver.h"

namespace ex3 {

void PDE::initializeTemperature(std::vector<std::vector<float>> initialT) {

    // clear the old temperature arrays
    for (int i = 0; i < T.size(); i++) {
        T[i].clear();
        newT[i].clear();
    }
    T.clear();
    newT.clear();

    // fill the temperature arrays with the initial state given
    T = initialT;
    newT = initialT;
}

void PDE::updateT() {
    for (int i = 0; i < T.size(); i++) {
        for (int j = 0; j < T[0].size(); j++) {
            T[i][j] = newT[i][j];
        }
    }
}

float PDE::singleExplicitEuler(int i, int j) {
    float dx = width / (T.size() - 2);
    float dy = height / (T[0].size() - 2);
    return dt * diffusivity * ((T[i + 1][j] - 2 * T[i][j] + T[i - 1][j]) / (dx * dx) + (T[i][j + 1] - 2 * T[i][j] + T[i][j - 1]) / (dy * dy)) + T[i][j];
}

void PDE::explicitEuler() {

    // compute explicit Euler for each tile except the border
    for (int i = 1; i < T.size() - 1; i++) {
        for (int j = 1; j < T[0].size() - 1; j++) {
            newT[i][j] = singleExplicitEuler(i, j);
        }
    }

    // update the temperatures from t to t + 1
    updateT();
}

void PDE::implicitEuler() {

    float dx = width / (T.size() - 2);
    float dy = height / (T[0].size() - 2);
    int system_size = T.size() * T[0].size();

    // sparse matrix using the util/pcgsolver.h files
    SparseMatrixf matrix(system_size);
    std::vector<float> rhs(system_size);
    std::vector<float> solution(system_size);

    // function to compute index from 2D to 1D
    int N = T[0].size();
    auto index = [N](int i, int j) {
        return i * N + j;
    };

    // linear system of equations
    for (int i = 1; i < T.size() - 1; i++) {
        for (int j = 1; j < T[0].size() - 1; j++) {
            rhs[index(i, j)] = T[i][j];
            matrix.set_element(index(i, j), index(i, j), 1.0f + 2.0f * diffusivity * dt * (1 / (dx * dx) + 1 / (dy * dy)));
            matrix.set_element(index(i, j), index(i - 1, j), - diffusivity * dt / (dx * dx));
            matrix.set_element(index(i, j), index(i + 1, j), - diffusivity * dt / (dx * dx));
            matrix.set_element(index(i, j), index(i, j - 1), - diffusivity * dt / (dy * dy));
            matrix.set_element(index(i, j), index(i, j + 1), - diffusivity * dt / (dy * dy));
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
                newT[i][j] = solution[index(i, j)];
            }
        }
    }

    // update the temperatures from t to t + 1
    updateT();
}

void PDE::printSingleExplicitEuler(int i, int j) {
    std::cout << "Single explicit step at (" << i << ", " << j << "):" << std::endl;
    std::cout << "  Before: " << T[i][j] << std::endl;
    std::cout << "  After: " << singleExplicitEuler(i, j) << std::endl << std::endl;
}

void PDE::drawTemperature(Renderer& renderer, float scale) {

    float cube_width = width / (T.size() - 2);
    float cube_length = height / (T[0].size() - 2);

    // find the maximum and minimum temperature
    float maxT = T[0][0];
    float minT = T[0][0];
    for (int i = 0; i < T.size(); i++) {
        for (int j = 0; j < T[0].size(); j++) {
            minT = glm::min(minT, T[i][j]);
            maxT = glm::max(maxT, T[i][j]);
        }
    }

    // draw each cell of T as a vertical box
    for (int i = 0; i < T.size(); i++) {
        for (int j = 0; j < T[0].size(); j++) {

            float alpha = (T[i][j] - minT) / (maxT - minT);
            float cube_height = glm::max(glm::abs(T[i][j]) * scale, 0.01f);
            int sign = T[i][j] >= 0.0f ? 1 : -1;

            renderer.drawCube(
                glm::vec3((i - 0.5f) * cube_width - (width / 2.0f), (j - 0.5f) * cube_length - (height / 2.0f), sign * cube_height / 2.0f),
                glm::vec3(0),
                glm::vec3(cube_width * 0.9f, cube_length * 0.9f, cube_height),
                glm::vec4(alpha, 0, 1.0f - alpha, 1)
            );
        }
    }
}

void PDE::addHeat(float x, float y, float heat) {

    float cube_width = width / (T.size() - 2);
    float cube_length = height / (T[0].size() - 2);

    int i = (x + (width / 2.0f)) / cube_width + 0.5f;
    int j = (y + (height / 2.0f)) / cube_length + 0.5f;

    T[i][j] += heat;
}

}