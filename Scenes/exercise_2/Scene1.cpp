#include "Scene1.h"
#include <iostream>
#include <imgui.h>

namespace ex2 {

void Scene1::init() {

    // add the exercise's box to the scene
    Box box;
    box.center_of_mass = glm::vec3(0, 0, 0);
    box.orientation = glm::quat(sqrt(0.5f), 0, 0, sqrt(0.5f));
    box.linear_velocity = glm::vec3(0, 0, 0);
    box.angular_velocity = glm::vec3(0, 0, 0);
    box.width = 1.0f;
    box.height = 0.6f;
    box.depth = 0.5f;
    box.mass = 2.0f;
    system.addBox(box);

    // print initial state
    system.printBox(0);
    system.printPointRelative(0, glm::vec3(-0.3, -0.5, -0.25));

    // apply the force to the box
    system.applyForce(0, glm::vec3(1, 1, 0), glm::vec3(0.3, 0.5, 0.25));
    system.eulerStep(2.0f);

    // print state after Euler step
    system.printBox(0);
    system.printPointRelative(0, glm::vec3(-0.3, -0.5, -0.25));
}

void Scene1::onDraw(Renderer& renderer) {

    // draw each box
    for (Box& box : system.boxes) {
        renderer.drawCube(box.center_of_mass, box.orientation, glm::vec3(box.width, box.height, box.depth), glm::vec4(1, 0, 0, 1));
    }
}

void Scene1::onGUI() {}

void Scene1::simulateStep() {}

} // namespace ex2