#include "Scene3.h"
#include <glm/gtx/quaternion.hpp>
#include <imgui.h>

void Scene3::init() {
    // Initialize values of the rigid body
    // Box1
    box1.center = glm::vec3(2.f, 0.f, 0.f);
    box1.dimensions = glm::vec3(1.f, 1.f, 1.f);
    box1.mass = 2.f;
    box1.rotation = glm::normalize(glm::quat(1.f, 0.f, 0.f, 0.f));
    box1.inertiaTensor = initializeInertia(box1.mass, box1.dimensions.x, box1.dimensions.z, box1.dimensions.y);    
    box1.linearVel = glm::vec3(-1.f, 0.f, 0.f);
    box1.angularVel = glm::vec3(0.f);
    initializeL(box1);
    box1.forces = std::vector<Force>();

    // Box2
    float pi=3.1415f;
    box2.center = glm::vec3(-2.f, 0.f, 0.f);
    box2.dimensions = glm::vec3(1.f, 1.f, 1.f);
    box2.mass = 2.f;
    box2.rotation = glm::normalize(glm::quat(cos(pi/8.f), 0.f, 0.f, sin(pi/8.f))+glm::quat(cos(pi/8.f), 0.f, sin(pi/8.f), 0.f));
    box2.inertiaTensor = initializeInertia(box2.mass, box2.dimensions.x, box2.dimensions.z, box2.dimensions.y);    
    box2.linearVel = glm::vec3(1.f, 0.f, 0.f);
    box2.angularVel = glm::vec3(0.f);
    initializeL(box2);
    box2.forces = std::vector<Force>();
}

void Scene3::onDraw(Renderer &renderer) {
    renderer.drawCube(box1.center, box1.rotation, box1.dimensions, glm::vec4(1,0,0,1));  
    renderer.drawCube(box2.center, box2.rotation, box2.dimensions, glm::vec4(0,0,1,1));  
}

void Scene3::simulateStep() {
    collisionSimulation(box1, box2);
    
    // Reinitialize so that we don't add forces indefinitely
    box1.forces.clear();

    rigidBodySimulation(box1, timeStep);
    rigidBodySimulation(box2, timeStep);
}

void Scene3::onGUI(){
    ImGui::SliderFloat("Time Step", &timeStep, 0.f, 0.5f);
    ImGui::SliderFloat("Coefficient of restitution", &c, 0.f, 1.f);
}


