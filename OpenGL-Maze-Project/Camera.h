#ifndef CAMERA_H
#define CAMERA_H

#include <gl/glm/glm.hpp>
#include <gl/glm/gtc/matrix_transform.hpp>
#include <SFML/Window.hpp>

class Camera {
public:
    glm::vec3 Position;
    glm::vec3 Front;
    glm::vec3 Up;
    float Yaw = -90.0f;
    float Pitch = 0.0f;
    float Speed = 2.0f;
    float Radius = 0.15f; // Player thickness for collision

    Camera(glm::vec3 position) : Position(position), Front(glm::vec3(0, 0, -1)), Up(glm::vec3(0, 1, 0)) {}

    glm::mat4 GetViewMatrix() {
        return glm::lookAt(Position, Position + Front, Up);
    }

    // Check if a position collides with a wall (maze value 1)
    bool isColliding(glm::vec3 pos, int maze[10][10], float worldScale) {
        // Convert world position to maze indices
        // We add/subtract radius to give the player some "thickness"
        float checkDirs[4][2] = { {Radius, Radius}, {Radius, -Radius}, {-Radius, Radius}, {-Radius, -Radius} };

        for (int i = 0; i < 4; i++) {
            int gridX = (int)((pos.x + checkDirs[i][0]) / worldScale + 0.5f);
            int gridZ = (int)((pos.z + checkDirs[i][1]) / worldScale + 0.5f);

            if (gridX >= 0 && gridX < 10 && gridZ >= 0 && gridZ < 10) {
                if (maze[gridX][gridZ] == 1) return true;
            }
        }
        return false;
    }

    void ProcessKeyboard(sf::Keyboard::Key key, float deltaTime, int maze[10][10], float worldScale) {
        float velocity = Speed * deltaTime;
        glm::vec3 newPos = Position;

        if (key == sf::Keyboard::W) newPos += Front * velocity;
        if (key == sf::Keyboard::S) newPos -= Front * velocity;
        if (key == sf::Keyboard::A) newPos -= glm::normalize(glm::cross(Front, Up)) * velocity;
        if (key == sf::Keyboard::D) newPos += glm::normalize(glm::cross(Front, Up)) * velocity;

        if (key == sf::Keyboard::Space) newPos.y += velocity;
        if (key == sf::Keyboard::LControl) newPos.y -= velocity;

        // Slide collision: Check X and Z independently so you don't "stick" to walls
        glm::vec3 testPosX = Position;
        testPosX.x = newPos.x;
        if (!isColliding(testPosX, maze, worldScale)) Position.x = newPos.x;

        glm::vec3 testPosZ = Position;
        testPosZ.z = newPos.z;
        if (!isColliding(testPosZ, maze, worldScale)) Position.z = newPos.z;

        // Vertical movement is free (no ceiling collision implemented)
        Position.y = newPos.y;
    }

    void ProcessMouse(float xoffset, float yoffset) {
        Yaw += xoffset * 0.15f;
        Pitch += yoffset * 0.15f;
        if (Pitch > 89.0f) Pitch = 89.0f;
        if (Pitch < -89.0f) Pitch = -89.0f;

        glm::vec3 front;
        front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        front.y = sin(glm::radians(Pitch));
        front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        Front = glm::normalize(front);
    }
};
#endif