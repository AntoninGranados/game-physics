#include "Rigidbodies.h"
#include "util/CollisionDetection.h"

namespace ex2 {

void Rigidbodies::addBox(Box& box) {
    computeInertiaTensor(box);
    boxes.push_back(box);
}

void Rigidbodies::addPlane(Plane& plane) {
    planes.push_back(plane);
}

void Rigidbodies::applyForce(size_t index, glm::vec3 force, glm::vec3 point) {
    boxes[index].total_force += force;
    boxes[index].total_torque += glm::cross(point - boxes[index].center_of_mass, force);
}

void Rigidbodies::computeInertiaTensor(Box& box) {

    float w = box.width;
    float h = box.height;
    float d = box.depth;
    float m = box.mass;

    box.inertia_tensor = glm::mat3(0.0f);
    box.inertia_tensor[0][0] = (1.0f / 12.0f) * m * (h * h + d * d);
    box.inertia_tensor[1][1] = (1.0f / 12.0f) * m * (w * w + d * d);
    box.inertia_tensor[2][2] = (1.0f / 12.0f) * m * (w * w + h * h);

}

void Rigidbodies::eulerStep(float dt) {

    // check collisions
    for (size_t i = 0; i < boxes.size(); i++) {
        for (size_t j = i + 1; j < boxes.size(); j++) {
            applyBoxCollision(i, j);
        }
        for (size_t j = 0; j < planes.size(); j++) {
            applyPlaneCollision(i, j);
        }
    }

    // update each box
    for (Box& box : boxes) {

        // update position and velocity
        box.center_of_mass += box.linear_velocity * dt;
        box.linear_velocity += (box.total_force / box.mass) * dt;

        // compute rotation matrix from quaternion
        box.orientation += glm::quat(0, box.angular_velocity.x, box.angular_velocity.y, box.angular_velocity.z) * box.orientation * dt / 2.0f;
        box.orientation = glm::normalize(box.orientation);
        glm::mat3 rotation_matrix = glm::mat3_cast(box.orientation);
        glm::mat3 world_inertia_tensor = rotation_matrix * glm::inverse(box.inertia_tensor) * glm::transpose(rotation_matrix);

        // update angular momentum and angular velocity
        box.angular_momentum += box.total_torque * dt;
        box.angular_velocity = world_inertia_tensor * box.angular_momentum;

        // reset forces and torques
        box.total_force = glm::vec3(0, 0, 0);
        box.total_torque = glm::vec3(0, 0, 0);
    }
}

void Rigidbodies::applyPlaneCollision(size_t box_index, size_t plane_index) {

    Box box = boxes[box_index];
    Plane plane = planes[plane_index];

    float minDepth = 0.0f;
    glm::vec3 collisionPoint;

    // assumes a single point from the box can intersect the plane
    for (int x = -1; x <= 1; x+=2) {
        for (int y = -1; y <= 1; y+=2) {
            for (int z = -1; z <= 1; z+=2) {
                glm::vec3 local = glm::vec3(x, y, z) * box.width * 0.5f;
                glm::vec3 p = box.center_of_mass + box.orientation * local;
                float d = glm::dot(plane.normal, p - plane.point);
                if (d < minDepth) {
                    minDepth = d;
                    collisionPoint = p;
                }
            }
        }
    }

    if (minDepth != 0.0f) {

        glm::vec3 x1 = collisionPoint - box.center_of_mass;
        
        // move center of mass to avoid sinking
        float slop = 0.01f;
        float percent = 0.8f;
        float correction = percent * glm::max(- minDepth - slop, 0.0f) * box.mass;
        box.center_of_mass += plane.normal * correction / box.mass;

        glm::vec3 v1 = box.linear_velocity + glm::cross(box.angular_velocity, x1);
        float v_rel = glm::dot(v1, plane.normal);

        if (v_rel < 0.0f) {

            // compute impulse
            float c = 0.5f;
            glm::mat3 rotation = glm::mat3_cast(box.orientation);
            glm::mat3 inertia = rotation * glm::inverse(box.inertia_tensor) * glm::transpose(rotation);
            float denominator = 1 / box.mass
                + glm::dot(glm::cross(inertia * glm::cross(x1, plane.normal), x1), plane.normal);
            float impulse = -(1.0f + c) * v_rel / denominator;

            // apply impulse to boxes
            box.linear_velocity += (impulse / box.mass) * plane.normal;
            box.angular_momentum += glm::cross(x1, impulse * plane.normal);
        }
    }
}

glm::mat4 Rigidbodies::getWorldFromBody(Box& box) {
    glm::mat4 rotation_matrix = glm::toMat4(box.orientation);
    glm::mat4 scale_matrix = glm::scale(glm::mat4(1.0f), glm::vec3(box.width, box.height, box.depth));
    glm::mat4 translation_matrix = glm::translate(glm::mat4(1.0), box.center_of_mass);
    return translation_matrix * rotation_matrix * scale_matrix;
}

void Rigidbodies::applyBoxCollision(size_t box_index1, size_t box_index2) {

    // boxes
    Box& box1 = boxes[box_index1];
    Box& box2 = boxes[box_index2];

    // world matrices
    glm::mat4 world_matrix1 = getWorldFromBody(box1);
    glm::mat4 world_matrix2 = getWorldFromBody(box2);

    // collision check
    CollisionInfo info = collisionTools::checkCollisionSAT(world_matrix1, world_matrix2);

    // apply collision response
    if (info.isColliding) {

        glm::vec3 x1 = info.collisionPointWorld - box1.center_of_mass;
        glm::vec3 x2 = info.collisionPointWorld - box2.center_of_mass;
        glm::vec3 v1 = box1.linear_velocity + glm::cross(box1.angular_velocity, x1);
        glm::vec3 v2 = box2.linear_velocity + glm::cross(box2.angular_velocity, x2);
        float v_rel = glm::dot(v1 - v2, info.normalWorld);

        if (v_rel < 0.0f) {

            // compute impulse
            float c = 0.5f;
            glm::mat3 rotation1 = glm::mat3_cast(box1.orientation);
            glm::mat3 inertia1 = rotation1 * glm::inverse(box1.inertia_tensor) * glm::transpose(rotation1);
            glm::mat3 rotation2 = glm::mat3_cast(box2.orientation);
            glm::mat3 inertia2 = rotation2 * glm::inverse(box2.inertia_tensor) * glm::transpose(rotation2);
            float inverse_mass1 = 1.0f / box1.mass;
            float inverse_mass2 = 1.0f / box2.mass;

            // move center of mass to avoid sinking
            float slop = 0.01f;
            float percent = 0.8f;
            float correction = percent * glm::max(info.depth - slop, 0.0f) / (inverse_mass1 + inverse_mass2);
            box1.center_of_mass += info.normalWorld * correction * inverse_mass1;
            box2.center_of_mass -= info.normalWorld * correction * inverse_mass2;

            // compute impulse
            float denominator = inverse_mass1 + inverse_mass2
                + glm::dot(glm::cross(inertia1 * glm::cross(x1, info.normalWorld), x1), info.normalWorld)
                + glm::dot(glm::cross(inertia2 * glm::cross(x2, info.normalWorld), x2), info.normalWorld);
            float impulse = -(1.0f + c) * v_rel / denominator;

            // apply impulse to boxes
            box1.linear_velocity += (impulse / box1.mass) * info.normalWorld;
            box2.linear_velocity -= (impulse / box2.mass) * info.normalWorld;
            box1.angular_momentum += glm::cross(x1, impulse * info.normalWorld);
            box2.angular_momentum -= glm::cross(x2, impulse * info.normalWorld);
        }
    }
}

void Rigidbodies::printBox(size_t index) {
    Box& box = boxes[index];
    std::cout << "Box:" << std::endl;
    std::cout << "  Center of mass: (" << box.center_of_mass.x << ", " << box.center_of_mass.y << ", " << box.center_of_mass.z << ")" << std::endl;
    std::cout << "  Orientation: (" << box.orientation.w << ", " << box.orientation.x << ", " << box.orientation.y << ", " << box.orientation.z << ")" << std::endl;
    std::cout << "  Linear velocity: (" << box.linear_velocity.x << ", " << box.linear_velocity.y << ", " << box.linear_velocity.z << ")" << std::endl;
    std::cout << "  Angular velocity: (" << box.angular_velocity.x << ", " << box.angular_velocity.y << ", " << box.angular_velocity.z << ")" << std::endl;
    std::cout << "  Angular momentum: (" << box.angular_momentum.x << ", " << box.angular_momentum.y << ", " << box.angular_momentum.z << ")" << std::endl;
    std::cout << "  Width: " << box.width << ", Height: " << box.height << ", Depth: " << box.depth << std::endl;
    std::cout << "  Mass: " << box.mass << std::endl << std::endl;
}

void Rigidbodies::printPointRelative(size_t index, glm::vec3 point_relative_position) {
    Box& box = boxes[index];
    glm::vec3 world_position = box.center_of_mass + point_relative_position;
    glm::vec3 world_velocity = box.linear_velocity + glm::cross(box.angular_velocity, point_relative_position);
    std::cout << "Point at relative position: (" << point_relative_position.x << ", " << point_relative_position.y << ", " << point_relative_position.z << ")" << std::endl;
    std::cout << "  World position: (" << world_position.x << ", " << world_position.y << ", " << world_position.z << ")" << std::endl;
    std::cout << "  World velocity: (" << world_velocity.x << ", " << world_velocity.y << ", " << world_velocity.z << ")" << std::endl << std::endl;
}

void Rigidbodies::printPointWorld(size_t index, glm::vec3 point_world_position) {
    Box& box = boxes[index];
    glm::vec3 relative_position = point_world_position - box.center_of_mass;
    glm::vec3 relative_velocity = box.linear_velocity + glm::cross(box.angular_velocity, relative_position);
    std::cout << "Point at world position: (" << point_world_position.x << ", " << point_world_position.y << ", " << point_world_position.z << ")" << std::endl;
    std::cout << "  Relative position: (" << relative_position.x << ", " << relative_position.y << ", " << relative_position.z << ")" << std::endl;
    std::cout << "  Relative velocity: (" << relative_velocity.x << ", " << relative_velocity.y << ", " << relative_velocity.z << ")" << std::endl << std::endl;
}

} // namespace ex2