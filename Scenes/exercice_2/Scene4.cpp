#include "Scene4.h"

#include <cstdlib>

#include <glm/gtc/type_ptr.hpp>

#include <imgui.h>

namespace ex2 {

namespace {

float randomFloat(float lo, float hi) {
    return lo + (hi - lo) * (std::rand() / (float)RAND_MAX);
}

glm::vec4 randomColor() {
    return glm::vec4(randomFloat(0.2f, 1.0f), randomFloat(0.2f, 1.0f), randomFloat(0.2f, 1.0f), 1.0f);
}

} // namespace

void Scene4::init() {
    const float halfSize = 2.5f;

    const int baseWidth = 3;
    const float blockSize = 1.0f;
    const float gap = 0.2f;
    const float spacing = blockSize + gap;

    for (int row = 0; row < baseWidth; ++row) {
        int count = baseWidth - row;
        float z = -halfSize + blockSize / 2 + row * spacing;
        for (int i = 0; i < count; ++i) {
            float x = (i - (count - 1) / 2.0f) * spacing;
            bodies.push_back(std::make_unique<Box>(1.0, glm::vec3(blockSize), randomColor()));
            bodies.back()->setPos(glm::vec3(x, 0, z));
        }
    }

    for (int axis = 0; axis < 3; ++axis) {
        for (float sign = -1.0f; sign <= 1.0f; sign += 2.0f) {
            glm::vec3 normal(0);
            normal[axis] = -sign;
            bodies.push_back(std::make_unique<Plane>(-normal * halfSize, normal));
        }
    }
}

void Scene4::onDraw(Renderer& renderer) {
    renderer.drawWireCube(glm::vec3(0), glm::vec3(5), glm::vec3(1));

    for (auto& body : bodies) body->draw(renderer);

    if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
        glm::vec3 direction = getMouseDirection(renderer.camera);

        RigidBody* closest = nullptr;
        float minDist = 1e10f;
        glm::vec3 closestHit;

        for (auto& body : bodies) {
            glm::vec3 hit;
            if (body->intersect(renderer.camera.position, direction, hit)) {
                float dist = glm::distance(renderer.camera.position, hit);
                if (dist < minDist) {
                    minDist = dist;
                    closestHit = hit;
                    closest = body.get();
                }
            }
        }

        if (closest) closest->applyImpulseAt(force * direction, closestHit - closest->getPos());
    }

    if (ImGui::IsMouseDown(ImGuiMouseButton_Middle)) {
        glm::vec3 direction = getMouseDirection(renderer.camera);
        glm::vec3 viewDir = -renderer.camera.forward();

        if (grabbed) {
            float cosAngle = glm::dot(direction, viewDir);
            if (cosAngle > 1e-6f) grabTarget = renderer.camera.position + direction * (grabDepth / cosAngle);

            glm::vec3 anchor = grabbed->getUdpdateAt(grabLocal).first;
            renderer.drawLine(anchor, grabTarget, glm::vec3(1.0f, 0.6f, 0.2f));
            renderer.drawSphere(grabTarget, 0.05f, glm::vec4(1.0f, 0.6f, 0.2f, 1.0f));
        } else if (ImGui::IsMouseClicked(ImGuiMouseButton_Middle) && !ImGui::GetIO().WantCaptureMouse) {
            float minDist = 1e10f;
            for (auto& body : bodies) {
                glm::vec3 hit;
                if (body->intersect(renderer.camera.position, direction, hit)) {
                    float dist = glm::distance(renderer.camera.position, hit);
                    if (dist < minDist) {
                        minDist = dist;
                        grabbed = body.get();
                        grabLocal = glm::inverse(body->getRot()) * (hit - body->getPos());
                        grabDepth = glm::dot(hit - renderer.camera.position, viewDir);
                        grabTarget = hit;
                    }
                }
            }
        }
    } else {
        grabbed = nullptr;
    }
}

void Scene4::onGUI() {
    ImGui::Text("Right click on an object to \'punch\' it");
    ImGui::Text("Hold middle click on a box to\n drag it with an elastic");
    ImGui::Separator();

    ImGui::SliderFloat("dt", &dt, 0.0f, 1.0f, "%.4f", ImGuiSliderFlags_Logarithmic);
    ImGui::SliderFloat("punch impulse", &force, 0.0f, 50.0f);
    ImGui::SliderFloat("drag stiffness", &dragStiffness, 0.0f, 200.0f);
    ImGui::SliderFloat("drag damping", &dragDamping, 0.0f, 20.0f);

    ImGui::Checkbox("Use Leap Frog", &useLeapFrog);

    ImGui::SeparatorText("Spawn");
    auto randomSpawnPos = []() {
        return glm::vec3(randomFloat(-1.0f, 1.0f), randomFloat(-1.0f, 1.0f), 1.5f);
    };
    if (ImGui::Button("Spawn box")) {
        float size = randomFloat(0.5f, 1.2f);
        bodies.push_back(std::make_unique<Box>(size * size * size, glm::vec3(size), randomColor()));
        bodies.back()->setPos(randomSpawnPos());
    }
    ImGui::SameLine();
    if (ImGui::Button("Spawn sphere")) {
        float radius = randomFloat(0.3f, 0.7f);
        float mass = 4.0f / 3.0f * glm::pi<float>() * radius * radius * radius;
        bodies.push_back(std::make_unique<Sphere>(mass, radius, randomColor()));
        bodies.back()->setPos(randomSpawnPos());
    }

    ImGui::SeparatorText("Collisions");
    ImGui::SliderFloat("restitution", &restitution, 0.0f, 1.0f);
    ImGui::SliderFloat("friction", &friction, 0.0f, 1.0f);

    ImGui::SeparatorText("Scene");
    ImGui::SliderFloat3("gravity", glm::value_ptr(gravity), -10.0f, 10.0f);
}

void Scene4::simulateStep() {
    appTime += ImGui::GetIO().DeltaTime;

    const int MAX_ITER = 50;
    int iter = 0;

    while (iter < MAX_ITER && appTime > simTime) {
        for (auto& body : bodies) body->applyForceAt(gravity * body->getMass(), glm::vec3(0));

        if (grabbed) {
            auto [anchor, anchorVel] = grabbed->getUdpdateAt(grabLocal);
            glm::vec3 F = dragStiffness * (grabTarget - anchor) - dragDamping * anchorVel;
            grabbed->applyForceAt(F, anchor - grabbed->getPos());
        }

        for (size_t i = 0; i < bodies.size(); ++i)
            for (size_t j = i + 1; j < bodies.size(); ++j)
                resolveCollision(restitution, friction, *bodies[i], *bodies[j]);

        for (auto& body : bodies) body->integrate(dt, useLeapFrog);

        simTime += dt;
        iter++;
    }
}

} // namespace ex2

