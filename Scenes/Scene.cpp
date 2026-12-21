#include "Scene.h"
#include <imgui.h>
#include <glm/gtx/quaternion.hpp>
#include "util/pcgsolver.h"


void Scene::onDraw(Renderer &renderer)
{
    // Get camera information
    cameraMatrix = renderer.camera.viewMatrix;
    fwd = inverse(cameraMatrix) * glm::vec4(0, 0, 1, 0);
    right = inverse(cameraMatrix) * glm::vec4(1, 0, 0, 0);
    up = inverse(cameraMatrix) * glm::vec4(0, 1, 0, 0);

    renderer.drawWireCube(glm::vec3(0), glm::vec3(5), glm::vec3(1));
    renderer.drawCube(
        glm::vec3(0,0,0), // center position
        glm::angleAxis(glm::radians(45.0f), glm::vec3(1.0f / sqrtf(2.f), 1.0f / sqrtf(2.f), 0.0f)), // rotation
        glm::vec3(0.5,0.5,0.5), // scale
        glm::vec4(1,0,0,1)); // color
}

void Scene::explicitDiscr(TempField &field, float dt, float nu) {
    int n = field.freedom.y;
    int m = field.freedom.x;
    float Dx = (field.domain.width.y - field.domain.width.x) / (n + 1);
    float Dy = (field.domain.height.y - field.domain.height.x) / (m + 1);
    std::vector<std::vector<float>> T = field.mat;

    // Indices 0 and n+1/m+1 are the bounds (always 0)
    for(int i=1; i<m+1; i++) {
        for(int j=1; j<n+1; j++) {
            field.mat[i][j] = T[i][j] + dt * nu * (
                (T[i+1][j] - 2*T[i][j] + T[i-1][j])/(Dx*Dx) +
                (T[i][j+1] - 2*T[i][j] + T[i][j-1])/(Dy*Dy));
        }
    }
}

void Scene::implicitDiscr(TempField &field, float dt, float nu) {
    int n = field.freedom.y;
    int m = field.freedom.x;
    float Dx = (field.domain.width.y - field.domain.width.x) / (n + 1);
    float Dy = (field.domain.height.y - field.domain.height.x) / (m + 1);
    std::vector<std::vector<float>> T = field.mat;
    
    int dim = (n+2)*(m+2);
    float alpha = (dt*nu)/(Dx*Dx);
    float beta = (dt*nu)/(Dy*Dy);
    float gamma = 1 + 2*alpha + 2*beta;
    SparseMatrixf A(dim, 5);
    for(int i=0; i<m+2; i++) {
        for(int j=0; j<n+2; j++) {
            A.set_element((n+2)*i + j, (n+2)*i + j, gamma);
            if(j>0) {
                A.set_element((n+2)*i + j, (n+2)*i + j-1, -beta);
            }
            if(j<n+1) {
                A.set_element((n+2)*i + j, (n+2)*i + j+1, -beta);
            }
            if(i>0) {
                A.set_element((n+2)*i + j, (n+2)*(i-1) + j, -alpha);
            }
            if(i<m+1) {
                A.set_element((n+2)*i + j, (n+2)*(i+1) + j, -alpha);
            }
        }
    }

    std::vector<float> b(dim, 0.f);
    for(int i=1; i<m+1; i++) {
        for(int j=1; j<n+1; j++) {
            b[(n+2)*i + j] = T[i][j];
        }
    }

    std::vector<float> x(dim, 0.f);
    SparsePCGSolver<float> solver;
    float res = 0.f;
    int it = 0;
    solver.solve(A, b, x, res, it);

    for(int i=1; i<m+1; i++) {
        for(int j=1; j<n+1; j++) {
            field.mat[i][j] = x[(n+2)*i + j];
        }
    }
    
}


void Scene::initMat(TempField &field) {
    int n = field.freedom.y;
    int m = field.freedom.x;

    field.mat.clear();
    for(int i=0; i<m+2; i++) {
        field.mat.push_back(std::vector<float>(n+2, 0.f));
    }
}
void Scene::randomNoise(TempField &field, float c) {
    initMat(field);
    for(int i=1; i<field.freedom.x+1; i++) {
        for(int j=1; j<field.freedom.y+1; j++) {
            field.mat[i][j] = (dis(gen) - 0.5f) * 2*c;
        }
    }
}

void Scene::drawField(Renderer &renderer, TempField field) {
    std::vector<float> data;
    for(int i=0; i<field.freedom.x +2; i++) {
        for(int j=0; j<field.freedom.y +2; j++) {
            data.push_back(field.mat[i][j]);
        }
    }
    renderer.drawImage(data, field.freedom.x+2, field.freedom.y+2);
}

