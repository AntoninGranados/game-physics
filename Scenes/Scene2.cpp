#include "Scene2.h"
#include <glm/gtx/quaternion.hpp>
#include <imgui.h>

void Scene2::init() {
    // Initialize values of the rigid body
    box.center = glm::vec3(0.f);
    box.dimensions = glm::vec3(1.f, 0.6f, 0.5f);
    box.mass = 2.f;
    box.rotation = glm::quat(1.f/sqrt(2.f), 0.f, 0.f, 1.f/sqrt(2.f));
    box.inertiaTensor = initializeInertia(box.mass, box.dimensions.x, box.dimensions.z, box.dimensions.y);    
    box.linearVel = glm::vec3(0.f);
    box.angularVel = glm::vec3(0.f);
    box.forces = std::vector<Force>();
}

void Scene2::onDraw(Renderer &renderer) {
    renderer.drawCube(box.center, box.rotation, box.dimensions, glm::vec4(1,0,0,1));  
}

void Scene2::simulateStep() {
    // Reinitialize so that we don't add forces indefinitely
    box.forces.clear();
    box.forces.push_back(extF);

    // Adding forces with inputs
    if(ImGui::IsKeyDown(ImGuiKey_W))
    {
        box.forces.push_back(
            Force {
                relPosFromWorld(box, box.center),
                addForce * glm::vec3(0,1,0),
            }
        );
    }
    if(ImGui::IsKeyDown(ImGuiKey_S))
    {
        box.forces.push_back(
            Force {
                relPosFromWorld(box, box.center),
                addForce * glm::vec3(0,-1,0),
            }
        );
    }
    if(ImGui::IsKeyDown(ImGuiKey_A))
    {
        box.forces.push_back(
            Force {
                relPosFromWorld(box, box.center),
                addForce * glm::vec3(-1,0,0),
            }
        );
    }
    if(ImGui::IsKeyDown(ImGuiKey_D))
    {
        box.forces.push_back(
            Force {
                relPosFromWorld(box, box.center),
                addForce * glm::vec3(1,0,0),
            }
        );
    }
    if(ImGui::IsKeyDown(ImGuiKey_Q))
    {
        box.forces.push_back(
            Force {
                relPosFromWorld(box, box.center),
                addForce * glm::vec3(0,0,1),
            }
        );
    }
    if(ImGui::IsKeyDown(ImGuiKey_E))
    {
        box.forces.push_back(
            Force {
                relPosFromWorld(box, box.center),
                addForce * glm::vec3(0,0,-1),
            }
        );
    }

    rigidBodySimulation(box, timeStep);

}

void Scene2::onGUI(){
    ImGui::SliderFloat("Time Step", &timeStep, 0.f, 0.05f);
}





