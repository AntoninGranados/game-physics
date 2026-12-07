#include "Scene.h"
#include <imgui.h>
#include <glm/gtx/quaternion.hpp>
#include "util/CollisionDetection.h"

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

void Scene::simulateStep() {
    // Timestep, takes framerate into account
    float realtimeDt = ImGui::GetIO().DeltaTime;

    // Gravity
    glm::vec3 gravityAccel = glm::vec3(0, 0, -9.81f);
    for (auto& particle : particles){
        particle.position += realtimeDt * particle.velocity;
        particle.lifetime += realtimeDt;
        particle.velocity += gravityAccel * realtimeDt;
    }

    // Movement of the particles
    for (auto& particle : particles){
        particle.position += 0.01f * particle.velocity;
        particle.lifetime += 0.01f;
    }
}




glm::mat3 Scene::initializeInertia(float m, float w, float h, float d) {
    // For a rectangular box, we have a formula for the inertia
    glm::vec3 col1(h*h + d*d, 0.f, 0.f);
    glm::vec3 col2(0.f, w*w + h*h, 0.f);
    glm::vec3 col3(0.f, 0.f, w*w + d*d);
    return (1.f/12.f * m) * glm::mat3(col1,col2,col3);
}

void Scene::initializeL(RigidBody &rb) {
    glm::mat3 rot = glm::toMat3(rb.rotation);
    glm::mat3 inv = rot * glm::inverse(rb.inertiaTensor) * glm::transpose(rot);
    rb.momentum = glm::inverse(inv) * rb.angularVel;
}


void Scene::rigidBodySimulation(RigidBody &rb, float timeStep) {
    // Current inertia tensor (inv = I-1)
    glm::mat3 rot = glm::toMat3(rb.rotation);       // glm is column major instead of row major, so it appears transposed?
    glm::mat3 inv = rot * glm::inverse(rb.inertiaTensor) * glm::transpose(rot);

    // External forces
    glm::vec3 F = glm::vec3(0.f);
    glm::vec3 q = glm::vec3(0.f);
    for(Force f : rb.forces) {
        F += f.value;
        q += glm::cross(f.point, f.value);
    }

    // Euler step (translation)
    rb.center += timeStep * rb.linearVel;
    rb.linearVel += timeStep * F / rb.mass;

    // Rotation
    rb.rotation += timeStep/2 * glm::quat(0.f, rb.angularVel.x, rb.angularVel.y, rb.angularVel.z) * rb.rotation;
    rb.rotation = glm::normalize(rb.rotation);  // Normalize rotation after each iteration
    rb.momentum += timeStep * q;

    rot = glm::toMat3(rb.rotation);
    inv = rot * glm::inverse(rb.inertiaTensor) * glm::transpose(rot);

    rb.angularVel = inv * rb.momentum;
}


void Scene::collisionSimulation(RigidBody &rb1, RigidBody &rb2) {
    glm::mat4 world1 = getWorldFromObj(rb1);
    glm::mat4 world2 = getWorldFromObj(rb2);
    CollisionInfo col = collisionTools::checkCollisionSAT(world1, world2);

    if(col.isColliding) {
        // World position of the collision point
        glm::vec3 xCol = col.collisionPointWorld;
        // Relative position of xCol in rb1
        glm::vec3 x1 = relPosFromWorld(rb1, xCol);
        // Relative position of xCol in rb2
        glm::vec3 x2 = relPosFromWorld(rb2, xCol);
        // World velocity of x1
        glm::vec3 v1 = worldVelFromRel(rb1, x1);
        // World velocity of x2
        glm::vec3 v2 = worldVelFromRel(rb2, x2);
        // Relative velocity of xCol (1 -> 2)
        glm::vec3 vr = v1-v2;

        glm::vec3 n = col.normalWorld;        
        float dot = glm::dot(vr,n);
        if(dot < 0) {
            // Calculate J
            glm::mat3 I1 = glm::inverse(rb1.inertiaTensor);
            glm::mat3 I2 = glm::inverse(rb2.inertiaTensor);
            float J = (-(1+c) * dot) / 
            (1/rb1.mass + 1/rb2.mass + glm::dot(
                glm::cross(I1 * glm::cross(x1,n), x1) + glm::cross(I2 * glm::cross(x2,n), x2) ,
                n) 
            );

            // Apply to both sides
            rb1.linearVel += (J/rb1.mass) * n;
            rb2.linearVel -= (J/rb2.mass) * n;
            rb1.momentum += glm::cross(x1, J*n);
            rb2.momentum -= glm::cross(x2, J*n);
        }
    }    
}


void Scene::fixedCollisions(RigidBody &rb, Body &fb) {
    glm::mat4 world1 = getWorldFromObj(rb);
    glm::mat4 world2 = getWorldFromObj(fb);
    CollisionInfo col = collisionTools::checkCollisionSAT(world1, world2);

    if(col.isColliding) {
        // World position of the collision point
        glm::vec3 xCol = col.collisionPointWorld;
        // Relative position of xCol in rb1
        glm::vec3 x1 = relPosFromWorld(rb, xCol);
        // World velocity of x1
        glm::vec3 v1 = worldVelFromRel(rb, x1);

        glm::vec3 n = col.normalWorld;        
        float dot = glm::dot(v1,n);
        if(dot < 0) {
            // Calculate J
            glm::mat3 I1 = glm::inverse(rb.inertiaTensor);
            float J = (-(1+c) * dot) / 
            (1/rb.mass + glm::dot(
                glm::cross(I1 * glm::cross(x1,n), x1) ,
                n) 
            );

            // Apply to the (not fixed) rigid body
            rb.linearVel += (J/rb.mass) * n;
            rb.momentum += glm::cross(x1, J*n);
        }
    }    
}


glm::mat4 Scene::getWorldFromObj(Body rb)
{
    glm::mat4 rotationMatrix = glm::toMat4(rb.rotation);
    glm::mat4 scaleMatrix = glm::scale(glm::mat4(1), rb.dimensions);
    glm::mat4 translationMatrix = glm::translate(glm::mat4(1), rb.center);
    return translationMatrix * rotationMatrix * scaleMatrix;
}

glm::vec3 Scene::worldPosFromRel(Body rb, glm::vec3 pos) {
    glm::mat3 rot = glm::toMat3(rb.rotation);
    return rb.center + rot * pos;
}

glm::vec3 Scene::relPosFromWorld(Body rb, glm::vec3 pos) {
    return pos - rb.center;
}

glm::vec3 Scene::worldVelFromRel(RigidBody rb, glm::vec3 pos) {
    return rb.linearVel + glm::cross(rb.angularVel, pos);
}
