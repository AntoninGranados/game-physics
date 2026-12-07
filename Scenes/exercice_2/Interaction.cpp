#include "RigidBody.h"

#include <limits>

#include <imgui.h>

#include "util/CollisionDetection.h"

#include "Camera.h"

namespace ex2 {

glm::vec3 getMouseDirection(Camera& camera) {
    ImVec2 mouse = ImGui::GetMousePos();

    float x = 2.0f * mouse.x / camera.width - 1.0f;
    float y = 1.0f - 2.0f * mouse.y / camera.height;

    // I have sincerely no idea why this is needed (issue with the camera conventions ?)
    x = x * 2.0f + 1.0f;
    y = y * 2.0f - 1.0f;

    float tanHalfFov = glm::tan(glm::radians(camera.fov) * 0.5f);

    glm::vec3 direction = -camera.forward()
        + x * camera.aspectRatio() * tanHalfFov * camera.right()
        + y * tanHalfFov * camera.up();

    return glm::normalize(direction);
}

// ==================== INTERSECTIONS ====================
bool Box::intersect(glm::vec3 rayOrigin, glm::vec3 rayDir, glm::vec3& hit) const {
    glm::mat3 R = glm::mat3_cast(rot);
    glm::mat3 invR = glm::transpose(R);

    glm::vec3 origin = invR * (rayOrigin - pos);
    glm::vec3 direction = invR * rayDir;

    glm::vec3 half = extent * 0.5f;

    float tMin = 0.0f;
    float tMax = std::numeric_limits<float>::max();

    for (int i = 0; i < 3; ++i) {
        if (std::abs(direction[i]) < 1e-6f) {
            if (origin[i] < -half[i] || origin[i] > half[i])
                return false;
        } else {
            float t1 = (-half[i] - origin[i]) / direction[i];
            float t2 = ( half[i] - origin[i]) / direction[i];

            if (t1 > t2) std::swap(t1, t2);

            tMin = std::fmax(tMin, t1);
            tMax = std::fmin(tMax, t2);

            if (tMin > tMax)
                return false;
        }
    }

    glm::vec3 localHit = origin + tMin * direction;
    hit = pos + R * localHit;

    return true;
}

bool Sphere::intersect(glm::vec3 rayOrigin, glm::vec3 rayDir, glm::vec3& hit) const {
    glm::vec3 oc = rayOrigin - pos;
    float b = glm::dot(oc, rayDir);
    float c = glm::dot(oc, oc) - radius * radius;
    float disc = b * b - c;
    if (disc < 0.0f) return false;

    float root = std::sqrt(disc);
    float t = -b - root;
    if (t < 0.0f) t = -b + root;
    if (t < 0.0f) return false;

    hit = rayOrigin + t * rayDir;
    return true;
}

// ==================== COLLISIONS ====================
CollisionInfo Box::collideWith(const Box& other) const {
    glm::mat4 worldFromObjA = other.getWorldFromObj();
    glm::mat4 worldFromObjB = getWorldFromObj();
    return collisionTools::checkCollisionSAT(worldFromObjA, worldFromObjB);
}

CollisionInfo Box::collideWith(const Plane& other) const {
    CollisionInfo info = other.collideWith(*this);
    info.normalWorld = -info.normalWorld;
    return info;
}

CollisionInfo Box::collideWith(const Sphere& other) const {
    glm::mat3 R = glm::mat3_cast(rot);
    glm::vec3 half = extent * 0.5f;
    glm::vec3 c = glm::transpose(R) * (other.getPos() - pos);
    glm::vec3 closest = glm::clamp(c, -half, half);
    glm::vec3 delta = c - closest;
    float dist = glm::length(delta);
    float r = other.getRadius();

    glm::vec3 normalLocal;
    float depth;

    if (dist > 1e-6f) {
        if (dist >= r) return CollisionInfo{ .isColliding = false };
        normalLocal = delta / dist;
        depth = r - dist;
    } else {
        int axis = 0;
        float minGap = half[0] - std::abs(c[0]);
        for (int i = 1; i < 3; ++i) {
            float gap = half[i] - std::abs(c[i]);
            if (gap < minGap) {
                minGap = gap;
                axis = i;
            }
        }
        float s = c[axis] >= 0.0f ? 1.0f : -1.0f;
        normalLocal = glm::vec3(0);
        normalLocal[axis] = s;
        closest[axis] = s * half[axis];
        depth = r + minGap;
    }

    return CollisionInfo{
        .isColliding = true,
        .collisionPointWorld = pos + R * closest,
        .normalWorld = R * normalLocal,
        .depth = depth
    };
}

CollisionInfo Plane::collideWith(const Box& other) const {
    float minDepth = 0.0f;
    glm::vec3 collisionPoint;

    // assumes a single point from the box can intersect the plane
    for (int x = -1; x <= 1; x+=2) {
        for (int y = -1; y <= 1; y+=2) {
            for (int z = -1; z <= 1; z+=2) {
                glm::vec3 local = glm::vec3(x, y, z) * other.getExtent() * 0.5f;

                glm::vec3 p = other.getPos() + other.getRot() * local;

                float d = glm::dot(normal, p - point);

                if (d < minDepth) {
                    minDepth = d;
                    collisionPoint = p;
                }
            }
        }
    }

    if (minDepth == 0.0f)
        return CollisionInfo{ .isColliding = false };

    return CollisionInfo{
        .isColliding = true,
        .collisionPointWorld = collisionPoint,
        .normalWorld = normal,
        .depth = -minDepth
    };
}

CollisionInfo Plane::collideWith(const Sphere& other) const {
    float d = glm::dot(normal, other.getPos() - point) - other.getRadius();
    if (d >= 0.0f) return CollisionInfo{ .isColliding = false };

    return CollisionInfo{
        .isColliding = true,
        .collisionPointWorld = other.getPos() - normal * other.getRadius(),
        .normalWorld = normal,
        .depth = -d
    };
}

CollisionInfo Sphere::collideWith(const Box& other) const {
    CollisionInfo info = other.collideWith(*this);
    info.normalWorld = -info.normalWorld;
    return info;
}

CollisionInfo Sphere::collideWith(const Plane& other) const {
    CollisionInfo info = other.collideWith(*this);
    info.normalWorld = -info.normalWorld;
    return info;
}

CollisionInfo Sphere::collideWith(const Sphere& other) const {
    glm::vec3 delta = other.getPos() - pos;
    float dist = glm::length(delta);
    float reach = radius + other.getRadius();
    if (dist >= reach) return CollisionInfo{ .isColliding = false };

    glm::vec3 n = dist > 1e-6f ? delta / dist : glm::vec3(0, 0, 1);
    float depth = reach - dist;

    return CollisionInfo{
        .isColliding = true,
        .collisionPointWorld = other.getPos() - n * (other.getRadius() - depth * 0.5f),
        .normalWorld = n,
        .depth = depth
    };
}

bool resolveCollision(float restitution, float friction, RigidBody& bodyA, RigidBody& bodyB) {
    float reach = bodyA.getBoundingRadius() + bodyB.getBoundingRadius();
    if (glm::distance(bodyA.pos, bodyB.pos) > reach) return false;

    CollisionInfo info = bodyA.collide(bodyB);
    if (!info.isColliding) return false;

    float invMassA = 1.0f / bodyA.mass;
    float invMassB = 1.0f / bodyB.mass;
    if (invMassA + invMassB == 0.0f) return false;

    glm::vec3 xA = info.collisionPointWorld - bodyA.pos;
    glm::vec3 xB = info.collisionPointWorld - bodyB.pos;

    // penetration correction
    const float slop = 0.01f;
    const float percent = 0.8f;
    float correction = percent * glm::max(info.depth - slop, 0.0f) / (invMassA + invMassB);
    bodyA.pos += info.normalWorld * correction * invMassA;
    bodyB.pos -= info.normalWorld * correction * invMassB;

    // collision response
    glm::vec3 vA = bodyA.vel + glm::cross(bodyA.w, xA);
    glm::vec3 vB = bodyB.vel + glm::cross(bodyB.w, xB);
    glm::vec3 vRel = vA - vB;

    glm::vec3 n = info.normalWorld;

    float vn = glm::dot(vRel, n);
    if (vn > 0) return false;

    auto effectiveMass = [&](glm::vec3 dir) {
        float den = invMassA + invMassB;
        den += glm::dot(glm::cross(bodyA.invI * glm::cross(xA, dir), xA), dir);
        den += glm::dot(glm::cross(bodyB.invI * glm::cross(xB, dir), xB), dir);
        return den;
    };

    float J = -(1 + restitution) * vn / effectiveMass(n);
    glm::vec3 impulse = J * n;

    glm::vec3 vT = vRel - vn * n;
    float vTLength = glm::length(vT);
    if (vTLength > 1e-6f) {
        glm::vec3 t = vT / vTLength;
        float jt = glm::min(friction * J, vTLength / effectiveMass(t));
        impulse -= jt * t;
    }

    if (invMassA > 0.0f) {
        bodyA.vel += impulse * invMassA;
        bodyA.L += glm::cross(xA, impulse);
        bodyA.w = bodyA.invI * bodyA.L;
    }
    if (invMassB > 0.0f) {
        bodyB.vel -= impulse * invMassB;
        bodyB.L -= glm::cross(xB, impulse);
        bodyB.w = bodyB.invI * bodyB.L;
    }

    return true;
}

} // ex2
