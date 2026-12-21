#include "Scene.h"
#include <random>

struct Particle
{
    glm::vec3 position;
    glm::vec3 velocity;
    glm::vec4 color;
    float lifetime;
};

class Scene0 : public Scene
{
    // Rotation of the cube
    float pitch = 0.f;
    float roll = 0.f;
    float yaw = 0.f;

    // Increments for the rotation
    float pitch_increment = 0.005f;
    float roll_increment = 0.005f;
    float yaw_increment = 0.005f;

    // Limits the number of particles at the same time
    int32_t launch_delay = 8;
    int32_t lastLaunch = 0;

    // List of particles in the scene
    std::vector<Particle> particles;    // Stores the list of created particles
    float timeStep = 2.f;

    // Methods from Scene
    virtual void onDraw(Renderer &renderer) override;
    virtual void simulateStep() override;
    virtual void onGUI() override;

    // Additional methods
    void launchSphere();

};