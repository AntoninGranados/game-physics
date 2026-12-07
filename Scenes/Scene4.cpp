#include "Scene4.h"
#include <glm/gtx/quaternion.hpp>
#include <imgui.h>



void Scene4::init() {
    // Initialize values of the rigid bodies
    for(int i=0; i<nb; i++) {
        RigidBody box;
        box.center = glm::vec3(2.f*i - nb, 0.f, 0.f);
        box.dimensions = dim;
        box.mass = mass;
        box.rotation = initRot;
        box.inertiaTensor = initializeInertia(box.mass, box.dimensions.x, box.dimensions.z, box.dimensions.y);
        box.linearVel = linVel;
        box.angularVel = angVel;
        initializeL(box);
        box.forces = std::vector<Force>();
        boxes.push_back(box);
    }
}

void Scene4::onDraw(Renderer &renderer) {
    for(RigidBody box:boxes) {
        renderer.drawCube(box.center, box.rotation, box.dimensions, glm::vec4(1,0,0,1));    
    } 
    renderer.drawQuad(glm::vec3(0.f, 0.f, floorHeight), glm::vec3(0.f), glm::vec2(scale, scale), glm::vec4(0.9, 0.9, 0.9,0.7));
}

void Scene4::simulateStep() {
    // Check collisions (change L)
    for(int i = 0; i<nb; i++) {
        for(int j=i+1; j<nb; j++) {
            collisionSimulation(boxes[i], boxes[j]);
        }
        fixedCollisions(boxes[i], floor);
    }

    // Forces
    for(int i=0; i<nb; i++) {
        boxes[i].forces.clear();

        // Gravity
        boxes[i].forces.push_back(GravityForce(boxes[i]));   // Gravity
    
        if(ImGui::IsKeyDown(ImGuiKey_W))
        {
            boxes[i].forces.push_back(
                Force {
                    relPosFromWorld(boxes[i], boxes[i].center),
                    addForce * glm::vec3(0,1,0),
                }
            );
        }
        if(ImGui::IsKeyDown(ImGuiKey_S))
        {
            boxes[i].forces.push_back(
                Force {
                    relPosFromWorld(boxes[i], boxes[i].center),
                    addForce * glm::vec3(0,-1,0),
                }
            );
        }
        if(ImGui::IsKeyDown(ImGuiKey_A))
        {
            boxes[i].forces.push_back(
                Force {
                    relPosFromWorld(boxes[i], boxes[i].center),
                    addForce * glm::vec3(-1,0,0),
                }
            );
        }
        if(ImGui::IsKeyDown(ImGuiKey_D))
        {
            boxes[i].forces.push_back(
                Force {
                    relPosFromWorld(boxes[i], boxes[i].center),
                    addForce * glm::vec3(1,0,0),
                }
            );
        }
        if(ImGui::IsKeyDown(ImGuiKey_Q))
        {
            boxes[i].forces.push_back(
                Force {
                    relPosFromWorld(boxes[i], boxes[i].center),
                    addForce * glm::vec3(0,0,1),
                }
            );
        }
        if(ImGui::IsKeyDown(ImGuiKey_E))
        {
            boxes[i].forces.push_back(
                Force {
                    relPosFromWorld(boxes[i], boxes[i].center),
                    addForce * glm::vec3(0,0,-1),
                }
            );
        }
    }
    
    // Rigid body simulation
    for(int i=0; i<nb; i++) {
        rigidBodySimulation(boxes[i], timeStep);
    }
}

void Scene4::onGUI() {
    ImGui::SliderFloat("Time step", &timeStep, 0.f, 0.05f);
    ImGui::SliderFloat("Coefficient of restitution", &c, 0.f, 1.f);
    ImGui::SliderFloat("Additional force", &addForce, 0.f, 50.f);
}

Force Scene4::GravityForce(RigidBody rb) {
    glm::vec3 gravityAccel = glm::vec3(0, 0, -9.81f);
    return Force {
        relPosFromWorld(rb, rb.center),
        gravityAccel,
    };
}

/*
void Scene4::CheckCollisionFloor() {
    // Only works for the floor, general planes need another method (with surface normal)
    for(auto &point : massPoints) {
        if(!point.fixed && point.position.z - radius <= floorHeight) {
            point.position.z = floorHeight + radius;
        }
    }
}
*/
