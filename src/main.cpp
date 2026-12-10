// Dependency Includes
#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "Shader.hpp"
#include "Window.hpp"
#include "Mesh.hpp"

// CPP Includes
#include <iostream>
#include <vector>

void processInput(GLFWwindow *window);

int main() 
{
    glfwInit(); // initialize glfw
    Window window(800, 600, "Game Engine");

    std::vector<float> vertices = { // my first triangle vertices?
        -0.5f, -0.5f, 0.0f,
        0.5f, -0.5f, 0.0f,
        0.0f, 0.5f, 0.0f
    };

    std::vector<float> vertices2 = { // my first triangle vertices?
        0.5f, 0.5f, 0.0f,
        0.7f, 0.5f, 0.0f,
        0.6f, 0.7f, 0.0f
    };

    Shader shader("shaders/vertex.txt", "shaders/fragment.txt");
    Mesh mesh(vertices);
    Mesh mesh2(vertices2);

    while(!glfwWindowShouldClose(*window.getWindow()))
    {
        // input
        processInput(*window.getWindow());

        // rendering goes here
        // color the screen
        glClearColor(0.2f, 0.4f, 0.5f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // 2. use our shader program when we want to render an object
        shader.use();
        // 3. now draw the object
        mesh.draw();
        mesh2.draw();

        // check and call events and swap the buffers
        window.swapBuffers();
        window.pollEvents();
    }

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow *window)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) // escape closes window?
        glfwSetWindowShouldClose(window, true);
}