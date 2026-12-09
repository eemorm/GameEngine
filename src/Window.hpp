// Dependency Includes
#include <glad/gl.h>
#include <GLFW/glfw3.h>

// CPP Includes
#include <iostream>

class Window
{
    private:
        GLFWwindow* window;
    public:
        static void framebuffer_size_callback(GLFWwindow* window, int width, int height)
        {
            glViewport(0, 0, width, height);
        }
        Window(int sizeX, int sizeY, const char* name)
        {
            glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); // this is setting the
            glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3); // glfw version to 3.3
            glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); // what does this do idek 
            // (edit: i think it makes modern glfw)
            glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // mac os specific
            // this compiled while listening to polonaise no 5 this is so epic

            window = glfwCreateWindow(sizeX, sizeY, name, NULL, NULL);
            if (window == NULL)
            {
                std::cout << "Failed to create GLFW window!" << std::endl;
                glfwTerminate();
            } 
            glfwMakeContextCurrent(window);

            if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) // initialize glad?
            {
                std::cout << "Failed to initialize GLAD" << std::endl;
            }

            glViewport(0, 0, 800, 600); 
            // this sets the viewport for opengl. first two is location of bottom left corner of window
            // and the last two are the size of the window
            glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
        }
        ~Window() {}
        void swapBuffers()
        {
            glfwSwapBuffers(window); // two buffer system: used so one buffer is not drawn while it is still being loaded
        }
        void pollEvents()
        {
            glfwPollEvents();
        }
        GLFWwindow** getWindow()
        {
            return &window;
        }
};