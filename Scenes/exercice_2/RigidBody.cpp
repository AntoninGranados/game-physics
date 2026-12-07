#include "RigidBody.h"

#include <cmath>
#include <limits>

#include "Renderer.h"

namespace ex2 {

void RigidBody::applyForceAt(glm::vec3 F_, glm::vec3 x) {
    if (std::isinf(mass)) return;
    q += glm::cross(x, F_);
    F += F_;
}

void RigidBody::applyImpulseAt(glm::vec3 J, glm::vec3 x) {
    if (std::isinf(mass)) return;
    vel += J / mass;
    L += glm::cross(x, J);
}

void RigidBody::integrate(float dt, bool useLeapFrog) {
    if (useLeapFrog) vel += dt / mass * F; // leap frog
    pos += dt * vel;
    if (!useLeapFrog) vel += dt / mass * F;

    glm::quat omega = glm::quat(0, w.x, w.y, w.z);
    rot += dt * 0.5f * omega * rot;
    rot = glm::normalize(rot);
    L += dt * q;
    glm::mat3 Rot = glm::toMat3(rot);
    invI = Rot * invI0 * glm::transpose(Rot);
    w = invI * L;

    q = glm::vec3(0);
    F = glm::vec3(0);
}

std::pair<glm::vec3, glm::vec3> RigidBody::getUdpdateAt(glm::vec3 x0) {
    glm::mat3 r = glm::toMat3(rot);
    glm::vec3 x = pos + r * x0;
    glm::vec3 v = vel + glm::cross(w, x - pos);
    return { x, v };
}

// ================ BOX ================
Box::Box(float mass, glm::vec3 extent, glm::vec4 color): RigidBody(mass, color), extent(extent) {
    float f = mass / 12.0;
    float x = extent.x * extent.x;
    float y = extent.y * extent.y;
    float z = extent.z * extent.z;

    invI0 = glm::inverse(glm::mat3(
        f * (y + z), 0, 0,
        0, f * (x + z), 0,
        0, 0, f * (x + y)
    ));

    glm::mat3 Rot = glm::toMat3(rot);
    invI = Rot * invI0 * glm::transpose(Rot);
    w = invI * L;
}

const glm::mat4 Box::getWorldFromObj() const {
    glm::mat4 R = glm::toMat4(rot);
    glm::mat4 S = glm::scale(glm::mat4(1.0), extent);
    glm::mat4 T = glm::translate(glm::mat4(1.0), pos);
    return T * R * S;
}

const void Box::draw(Renderer& renderer) const {
    renderer.drawCube(pos, rot, extent, color);
}

// ================ PLANE ================
Plane::Plane(glm::vec3 point, glm::vec3 normal):
    RigidBody(std::numeric_limits<float>::infinity()), point(point), normal(normal) {
    invI0 = glm::mat3(0);
    invI = glm::mat3(0);
}

// ================ SPHERE ================
Sphere::Sphere(float mass, float radius, glm::vec4 color): RigidBody(mass, color), radius(radius) {
    float inertia = 0.4f * mass * radius * radius;
    invI0 = glm::mat3(1.0f / inertia);
    invI = invI0;
    w = invI * L;
}

const glm::mat4 Sphere::getWorldFromObj() const {
    glm::mat4 R = glm::toMat4(rot);
    glm::mat4 S = glm::scale(glm::mat4(1.0), glm::vec3(radius));
    glm::mat4 T = glm::translate(glm::mat4(1.0), pos);
    return T * R * S;
}

const void Sphere::draw(Renderer& renderer) const {
    renderer.drawSphere(pos, radius, color);
}


} // ex2

