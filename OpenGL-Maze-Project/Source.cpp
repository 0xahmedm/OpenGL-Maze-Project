#include <gl/glew/glew.h>
#include <SFML/Graphics.hpp>
#include <SFML/OpenGL.hpp>
#include <iostream>
#include <cmath>

#include "Math.h"
#include "Camera.h"
#include "Shader.h"

const GLint WIDTH = 800, HEIGHT = 800;
const float WORLD_SCALE = 0.6f;

// Player start position
Camera camera(Vec3(1.f * WORLD_SCALE, 0.5f, 1.f * WORLD_SCALE));
sf::Clock deltaClock;

int maze[10][10] = {
    {1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,1,0,0,0,0,1},
    {1,0,1,0,1,0,1,1,0,1},
    {1,0,1,0,0,0,0,1,0,1},
    {1,0,1,1,1,1,0,1,0,1},
    {1,0,0,0,0,1,0,0,0,1},
    {1,1,1,1,0,1,1,1,0,1},
    {1,0,0,0,0,0,0,1,0,1},
    {1,0,1,1,1,1,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1}
};

unsigned int loadTexture(const char* path) {
    unsigned int textureID;
    glGenTextures(1, &textureID);
    sf::Image image;
    if (image.loadFromFile(path)) {
        image.flipVertically();
        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(
            GL_TEXTURE_2D, 0, GL_RGBA,
            image.getSize().x, image.getSize().y,
            0, GL_RGBA, GL_UNSIGNED_BYTE, image.getPixelsPtr()
        );
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    }
    return textureID;
}

void renderCube(unsigned int vao) {
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

int main() {
    sf::ContextSettings context(24);
    sf::Window window(
        sf::VideoMode(WIDTH, HEIGHT),
        "Maze Project",
        sf::Style::Close,
        context
    );

    window.setMouseCursorVisible(false);
    window.setMouseCursorGrabbed(true);

    glewInit();
    glEnable(GL_DEPTH_TEST);

    Shader ourShader("VS.glsl", "FS.glsl");

    // Unit cube
    float vertices[] = {
        -0.5f,-0.5f,-0.5f, 0,0,-1, 0,0,
         0.5f, 0.5f,-0.5f, 0,0,-1, 1,1,
         0.5f,-0.5f,-0.5f, 0,0,-1, 1,0,
         0.5f, 0.5f,-0.5f, 0,0,-1, 1,1,
        -0.5f,-0.5f,-0.5f, 0,0,-1, 0,0,
        -0.5f, 0.5f,-0.5f, 0,0,-1, 0,1,

        -0.5f,-0.5f, 0.5f, 0,0, 1, 0,0,
         0.5f,-0.5f, 0.5f, 0,0, 1, 1,0,
         0.5f, 0.5f, 0.5f, 0,0, 1, 1,1,
         0.5f, 0.5f, 0.5f, 0,0, 1, 1,1,
        -0.5f, 0.5f, 0.5f, 0,0, 1, 0,1,
        -0.5f,-0.5f, 0.5f, 0,0, 1, 0,0,

        -0.5f, 0.5f, 0.5f,-1,0,0, 1,0,
        -0.5f, 0.5f,-0.5f,-1,0,0, 1,1,
        -0.5f,-0.5f,-0.5f,-1,0,0, 0,1,
        -0.5f,-0.5f,-0.5f,-1,0,0, 0,1,
        -0.5f,-0.5f, 0.5f,-1,0,0, 0,0,
        -0.5f, 0.5f, 0.5f,-1,0,0, 1,0,

         0.5f, 0.5f, 0.5f, 1,0,0, 1,0,
         0.5f,-0.5f,-0.5f, 1,0,0, 0,1,
         0.5f, 0.5f,-0.5f, 1,0,0, 1,1,
         0.5f,-0.5f,-0.5f, 1,0,0, 0,1,
         0.5f, 0.5f, 0.5f, 1,0,0, 1,0,
         0.5f,-0.5f, 0.5f, 1,0,0, 0,0,

        -0.5f,-0.5f,-0.5f, 0,-1,0, 0,1,
         0.5f,-0.5f,-0.5f, 0,-1,0, 1,1,
         0.5f,-0.5f, 0.5f, 0,-1,0, 1,0,
         0.5f,-0.5f, 0.5f, 0,-1,0, 1,0,
        -0.5f,-0.5f, 0.5f, 0,-1,0, 0,0,
        -0.5f,-0.5f,-0.5f, 0,-1,0, 0,1,

        -0.5f, 0.5f,-0.5f, 0,1,0, 0,1,
         0.5f, 0.5f, 0.5f, 0,1,0, 1,0,
         0.5f, 0.5f,-0.5f, 0,1,0, 1,1,
         0.5f, 0.5f, 0.5f, 0,1,0, 1,0,
        -0.5f, 0.5f,-0.5f, 0,1,0, 0,1,
        -0.5f, 0.5f, 0.5f, 0,1,0, 0,0
    };

    unsigned int VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    unsigned int wallTex = loadTexture("wall_cobblestone_1024px.png");
    unsigned int floorTex = loadTexture("StoneFloorTexture.png");

    while (window.isOpen()) {
        float deltaTime = deltaClock.restart().asSeconds();
        sf::Event event;

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseMoved) {
                float xoff = event.mouseMove.x - WIDTH / 2.0f;
                float yoff = HEIGHT / 2.0f - event.mouseMove.y;
                sf::Mouse::setPosition({ WIDTH / 2, HEIGHT / 2 }, window);
                camera.ProcessMouse(xoff, yoff);
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) camera.ProcessKeyboard(sf::Keyboard::W, deltaTime, maze, WORLD_SCALE);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) camera.ProcessKeyboard(sf::Keyboard::S, deltaTime, maze, WORLD_SCALE);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) camera.ProcessKeyboard(sf::Keyboard::A, deltaTime, maze, WORLD_SCALE);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) camera.ProcessKeyboard(sf::Keyboard::D, deltaTime, maze, WORLD_SCALE);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) camera.ProcessKeyboard(sf::Keyboard::Space, deltaTime, maze, WORLD_SCALE);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::LControl)) camera.ProcessKeyboard(sf::Keyboard::LControl, deltaTime, maze, WORLD_SCALE);

        glClearColor(0.05f, 0.05f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        ourShader.use();

        glUniform3f(glGetUniformLocation(ourShader.ID, "lightPos"),
            camera.Position.x, camera.Position.y, camera.Position.z);
        glUniform3f(glGetUniformLocation(ourShader.ID, "viewPos"),
            camera.Position.x, camera.Position.y, camera.Position.z);
        glUniform3f(glGetUniformLocation(ourShader.ID, "lightColor"), 1, 0.9f, 0.8f);

        Mat4 projection = Mat4::perspective(
            80.0f * 3.14159f / 180.0f,
            (float)WIDTH / HEIGHT,
            0.01f, 100.0f
        );

        Mat4 view = camera.GetViewMatrix();

        glUniformMatrix4fv(glGetUniformLocation(ourShader.ID, "projection"), 1, GL_FALSE, projection.m);
        glUniformMatrix4fv(glGetUniformLocation(ourShader.ID, "view"), 1, GL_FALSE, view.m);

        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {

                Mat4 model =
                    Mat4::translate(Vec3(i * WORLD_SCALE, -0.1f, j * WORLD_SCALE)) *
                    Mat4::scale(WORLD_SCALE);

                glUniformMatrix4fv(glGetUniformLocation(ourShader.ID, "model"), 1, GL_FALSE, model.m);
                glBindTexture(GL_TEXTURE_2D, floorTex);
                renderCube(VAO);

                if (maze[i][j] == 1) {
                    float wallHeight = WORLD_SCALE * 1.5f; // double height
                    model =
                        Mat4::translate(Vec3(i * WORLD_SCALE, wallHeight / 1.5f, j * WORLD_SCALE)) *
                        Mat4::scale(Vec3(WORLD_SCALE, wallHeight, WORLD_SCALE));

                    glUniformMatrix4fv(glGetUniformLocation(ourShader.ID, "model"), 1, GL_FALSE, model.m);
                    glBindTexture(GL_TEXTURE_2D, wallTex);
                    renderCube(VAO);
                }

            }
        }

        window.display();
    }

    return 0;
}
