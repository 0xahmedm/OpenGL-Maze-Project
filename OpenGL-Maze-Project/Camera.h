#ifndef CAMERA_H
#define CAMERA_H

#include <SFML/Window.hpp>
#include "Math.h"

class Camera {
public:
    Vec3 Position;
    Vec3 Front;
    Vec3 Up;

    float Yaw = -90.0f;
    float Pitch = 0.0f;
    float Speed = 1.0f;
    float Radius = 0.15f;

    Camera(Vec3 pos) : Position(pos), Front(0, 0, -1), Up(0, 1, 0) {}

    Mat4 GetViewMatrix() {
        return Mat4::lookAt(Position, Position + Front, Up);
    }

    bool isColliding(Vec3 pos, int maze[10][10], float scale) {
        float dirs[4][2] = { {Radius,Radius},{Radius,-Radius},{-Radius,Radius},{-Radius,-Radius} };
        for (auto& d : dirs) {
            int x = int((pos.x + d[0]) / scale + 0.5f);
            int z = int((pos.z + d[1]) / scale + 0.5f);
            if (x >= 0 && x < 10 && z >= 0 && z < 10 && maze[x][z] == 1)
                return true;
        }
        return false;
    }

    void ProcessKeyboard(sf::Keyboard::Key key, float dt, int maze[10][10], float scale) {
        float v = Speed * dt;
        Vec3 newPos = Position;

        if (key == sf::Keyboard::W) newPos = newPos + Front * v;
        if (key == sf::Keyboard::S) newPos = newPos - Front * v;
        Vec3 right = normalize(cross(Front, Up));
        if (key == sf::Keyboard::A) newPos = newPos - right * v;
        if (key == sf::Keyboard::D) newPos = newPos + right * v;
        // Remove Space / LControl vertical movement

        // Collision X
        Vec3 test = Position; test.x = newPos.x;
        if (!isColliding(test, maze, scale)) Position.x = newPos.x;

        // Collision Z
        test = Position; test.z = newPos.z;
        if (!isColliding(test, maze, scale)) Position.z = newPos.z;

        // Lock Y to floor
        Position.y = 0.5f; // standing height
    }


    void ProcessMouse(float xoff, float yoff) {
        Yaw += xoff * 0.15f;
        Pitch += yoff * 0.15f;
        if (Pitch > 89) Pitch = 89;
        if (Pitch < -89) Pitch = -89;

        float ry = Yaw * 3.14159f / 180.0f;
        float rp = Pitch * 3.14159f / 180.0f;
        Front = normalize(Vec3(
            cos(ry) * cos(rp),
            sin(rp),
            sin(ry) * cos(rp)
        ));
    }
};

#endif
