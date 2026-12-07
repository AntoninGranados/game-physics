#pragma once

#include <limits>
#include <utility>

#include <glm/glm.hpp>
#include <glm/gtx/quaternion.hpp>

#include "util/CollisionInfo.h"

class Renderer;
class Camera;

namespace ex2 {

class Box;
class Plane;
class Sphere;

inline const glm::vec4 defaultColor = glm::vec4(1.0f, 0.0f, 1.0f, 1.0f);

class RigidBody {
public:
    RigidBody(float mass, glm::vec4 color = defaultColor): mass(mass), color(color) {};
    virtual ~RigidBody() = default;

    void applyForceAt(glm::vec3 F, glm::vec3 x);
    void applyImpulseAt(glm::vec3 J, glm::vec3 x);
    void integrate(float dt, bool useLeapFrog = false);

    std::pair<glm::vec3, glm::vec3> getUdpdateAt(glm::vec3 x0);

    const glm::vec3 getPos() const { return pos; }
    void setPos(glm::vec3 newPos) { pos = newPos; }
    const glm::vec3 getLinearVel() const { return vel; }
    void setLinearVel(glm::vec3 newVel) { vel = newVel; }

    const glm::quat getRot() const { return rot; }
    void setRot(glm::quat newRot) {
        rot = newRot;
        glm::mat3 R = glm::toMat3(rot);
        invI = R * invI0 * glm::transpose(R);
        w = invI * L;
    }
    const glm::vec3 getAngularVel() const { return w; }
    void setAngularVel(glm::vec3 newW) { w = newW; }

    const float getMass() const { return mass; }

    virtual const glm::mat4 getWorldFromObj() const = 0;

    virtual const void draw(Renderer& renderer) const = 0;

    virtual bool intersect(glm::vec3 rayOrigin, glm::vec3 rayDir, glm::vec3& hit) const = 0;

    virtual float getBoundingRadius() const = 0;

    virtual CollisionInfo collide(const RigidBody& other) const = 0;
    virtual CollisionInfo collideWith(const Box& other) const = 0;
    virtual CollisionInfo collideWith(const Plane& other) const = 0;
    virtual CollisionInfo collideWith(const Sphere& other) const = 0;

protected:
    glm::vec3 pos = glm::vec3(0);
    glm::quat rot = glm::quat(glm::vec3(0));

    float mass = 0.0;
    glm::vec4 color;
    glm::vec3 vel = glm::vec3(0);

    glm::vec3 w = glm::vec3(0);
    glm::mat3 invI = glm::mat3(1);
    glm::mat3 invI0 = glm::mat3(1);
    glm::vec3 L = glm::vec3(0);

    glm::vec3 F = glm::vec3(0);
    glm::vec3 q = glm::vec3(0);

    friend bool resolveCollision(float restitution, float friction, RigidBody& bodyA, RigidBody& bodyB);
};

class Box: public RigidBody {
public:
    Box(float mass, glm::vec3 extent, glm::vec4 color = defaultColor);

    const glm::vec3 getExtent() const { return extent; }

    const glm::mat4 getWorldFromObj() const override;
    const void draw(Renderer& renderer) const override;
    bool intersect(glm::vec3 rayOrigin, glm::vec3 rayDir, glm::vec3& hit) const override;
    float getBoundingRadius() const override { return glm::length(extent) * 0.5f; }

    CollisionInfo collide(const RigidBody& other) const override { return other.collideWith(*this); }
    CollisionInfo collideWith(const Box& other) const override;
    CollisionInfo collideWith(const Plane& other) const override;
    CollisionInfo collideWith(const Sphere& other) const override;

private:
    glm::vec3 extent;
};

// Infinite static (infinite mass) plane
// Separates the space in half, the half in the direction of the normal is outside
class Plane: public RigidBody {
public:
    Plane(glm::vec3 point, glm::vec3 normal);

    const glm::vec3 getPoint() const { return point; }
    const glm::vec3 getNormal() const { return normal; }

    // because plane are not interactible/invisible, all the functions do nothing
    const glm::mat4 getWorldFromObj() const override { return glm::mat4(0); };
    const void draw(Renderer& renderer) const override {};
    bool intersect(glm::vec3 rayOrigin, glm::vec3 rayDir, glm::vec3& hit) const override { return false; }
    float getBoundingRadius() const override { return std::numeric_limits<float>::infinity(); }

    CollisionInfo collide(const RigidBody& other) const override { return other.collideWith(*this); }
    CollisionInfo collideWith(const Box& other) const override;
    CollisionInfo collideWith(const Plane& other) const override { return CollisionInfo{ .isColliding = false }; }
    CollisionInfo collideWith(const Sphere& other) const override;

private:
    glm::vec3 point, normal;
};

class Sphere: public RigidBody {
public:
    Sphere(float mass, float radius, glm::vec4 color = defaultColor);

    float getRadius() const { return radius; }

    const glm::mat4 getWorldFromObj() const override;
    const void draw(Renderer& renderer) const override;
    bool intersect(glm::vec3 rayOrigin, glm::vec3 rayDir, glm::vec3& hit) const override;
    float getBoundingRadius() const override { return radius; }

    CollisionInfo collide(const RigidBody& other) const override { return other.collideWith(*this); }
    CollisionInfo collideWith(const Box& other) const override;
    CollisionInfo collideWith(const Plane& other) const override;
    CollisionInfo collideWith(const Sphere& other) const override;

private:
    float radius;
};

glm::vec3 getMouseDirection(Camera& camera);
bool resolveCollision(float restitution, float friction, RigidBody& bodyA, RigidBody& bodyB);

} // ex2

