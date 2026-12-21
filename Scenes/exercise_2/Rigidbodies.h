#pragma once
#include "Renderer.h"

namespace ex2 {

struct Plane {
    glm::vec3 normal = glm::vec3(0, 0, 1);
    glm::vec3 point = glm::vec3(0, 0, 0);
};

struct Box {
    glm::vec3 center_of_mass = glm::vec3(0, 0, 0);
    glm::quat orientation = glm::quat(1, 0, 0, 0);
    glm::vec3 linear_velocity = glm::vec3(0, 0, 0);
    glm::vec3 angular_velocity = glm::vec3(0, 0, 0);
    glm::vec3 angular_momentum = glm::vec3(0, 0, 0);
    glm::mat3 inertia_tensor;
    float width = 1.0f;
    float height = 1.0f;
    float depth = 1.0f;
    float mass = 1.0f;
    glm::vec3 total_force = glm::vec3(0, 0, 0);
    glm::vec3 total_torque = glm::vec3(0, 0, 0);
    glm::vec4 color = glm::vec4(1, 0, 0, 1);
};

struct Rigidbodies {

    std::vector<Box> boxes;
    std::vector<Plane> planes;

    void addBox(Box& box);
    void addPlane(Plane& plane);
    void applyForce(size_t index, glm::vec3 force, glm::vec3 point);
    void computeInertiaTensor(Box& box);
    void eulerStep(float dt);
    glm::mat4 getWorldFromBody(Box& box);
    void applyBoxCollision(size_t box_index1, size_t box_index2);
    void applyPlaneCollision(size_t box_index, size_t plane_index);

    void printBox(size_t index);
    void printPointRelative(size_t index, glm::vec3 point_relative_position);
    void printPointWorld(size_t index, glm::vec3 point_world_position);
};

} // namespace ex2