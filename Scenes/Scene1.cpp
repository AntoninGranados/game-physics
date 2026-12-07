#include "Scene1.h"
#include <glm/gtx/quaternion.hpp>



void Scene1::init() {
    // Initialize values of the rigid body
    box.center = glm::vec3(0.f);
    box.dimensions = glm::vec3(1.f, 0.6f, 0.5f);
    box.mass = 2.f;
    box.rotation = glm::quat(1.f/sqrt(2.f), 0.f, 0.f, 1.f/sqrt(2.f));
    box.inertiaTensor = initializeInertia(box.mass, box.dimensions.x, box.dimensions.z, box.dimensions.y);    
    box.linearVel = glm::vec3(0.f);
    box.angularVel = glm::vec3(0.f);

    // Initialize angular momentum
    initializeL(box);

    // External force
    Force f {
        relPosFromWorld(box, glm::vec3(0.3f, 0.5f, 0.25f)),       // Application point in the body referential
        glm::vec3(1.f,1.f,0.f),
    };

    box.forces = std::vector<Force>();
    box.forces.push_back(f);


    rigidBodySimulation(box, timeStep);
        
    
    glm::vec3 x(-0.3f, -0.5f, -0.25f);
    glm::vec3 xi = relPosFromWorld(box, x);
    std::cout << "Position: " << xi[0] << ", " << xi[1] << ", " << xi[2] << std::endl;
    glm::vec3 vi = worldVelFromRel(box, xi);
    std::cout << "Velocity: " << vi[0] << ", " << vi[1] << ", " << vi[2] << std::endl;  // C'est pas les bonnes valeurs pour w (angular velocity) et donc pour vi
    
}