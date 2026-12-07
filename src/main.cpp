// Dependency Includes
#include <glad/gl.h>
#include <GLFW/glfw3.h>

// CPP Includes
#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);

int main() 
{
    const char *vertexShaderSource = "#version 330 core\n" // vertex shader?
        "layout (location = 0) in vec3 aPos;\n" // set location of input variable, a vector3 named aPos
        "void main()\n"
        "{\n"
        " gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n" // set gl_Position to the input vec3 and 1.0 for w
        "}\0";

    const char *fragmentShaderSource = "#version 330 core\n" // my pithy attempt at doing the same thing as above
        "out vec4 FragColor;\n" 
        "void main()\n"
        "{\n"
        "FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
        "}\0";

    glfwInit(); // initialize glfw
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); // this is setting the
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3); // glfw version to 3.3
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); // what does this do idek 
    // (edit: i think it makes modern glfw)
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // mac os specific
    // this compiled while listening to polonaise no 5 this is so epic

    GLFWwindow* window = glfwCreateWindow(800, 600, "Game Engine", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window!" << std::endl;
        glfwTerminate();
        return -1;
    } 
    glfwMakeContextCurrent(window);

    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) // initialize glad?
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glViewport(0, 0, 800, 600); 
    // this sets the viewport for opengl. first two is location of bottom left corner of window
    // and the last two are the size of the window
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    float vertices[] = { // my first triangle vertices?
        -0.5f, -0.5f, 0.0f,
        0.5f, -0.5f, 0.0f,
        0.0f, 0.5f, 0.0f
    };

    unsigned int VBO; // vertex buffer object to store vertices
    glGenBuffers(1, &VBO); // generate id
    glBindBuffer(GL_ARRAY_BUFFER, VBO); // bind buffer to array buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); 
    /*
        • GL_STREAM_DRAW: the data is set only once and used by the GPU at most a few times.
        • GL_STATIC_DRAW: the data is set only once and used many times.
        • GL_DYNAMIC_DRAW: the data is changed a lot and used many times.

        from LearnOpenGL
    */

    unsigned int vertexShader; // id for vertex shader
    vertexShader = glCreateShader(GL_VERTEX_SHADER); // create id for vertex shader
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL); // copies vertices into the buffer
    // take in vertexShader, take in 1 string as source code for the shader, take in the source code
    glCompileShader(vertexShader);

    // did this succeed? idk
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if(!success)
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" <<
        infoLog << std::endl;
    }

    // same but for fragment shader
    unsigned int fragmentShader;
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    // fragment shader more like dragment shader

    unsigned int shaderProgram; // create shader program to link the vertex and frag shaders
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram); // is this the end
    // when used it will be the shader program for all shader and rendering calls from now on
    glDeleteShader(vertexShader); // bye bye
    glDeleteShader(fragmentShader); // u kinda useless now

    unsigned int VAO; // vertex array object, makes it so we don't have to manually do these shaders each time?
    glGenVertexArrays(1, &VAO); // generate buffers
    glBindVertexArray(VAO); // bind to current buffer

    // 1. then set the vertex attributes pointers
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float),
    (void*)0);
    glEnableVertexAttribArray(0);
    // i dont want to summarize all this
    /*
        The first parameter specifies which vertex attribute we want to configure. Remember that we
        specified the location of the position vertex attribute in the vertex shader with layout
        (location = 0). This sets the location of the vertex attribute to 0 and since we want to
        pass data to this vertex attribute, we pass in 0.
        • The next argument specifies the size of the vertex attribute. The vertex attribute is a vec3 so
        it is composed of 3 values.
        • The third argument specifies the type of the data which is GL_FLOAT (a vec* in GLSL
        consists of floating point values).
        • The next argument specifies if we want the data to be normalized. If we’re inputting integer
        data types (int, byte) and we’ve set this to GL_TRUE, the integer data is normalized to 0 (or
        -1 for signed data) and 1 when converted to float. This is not relevant for us so we’ll leave
        this at GL_FALSE.
        • The fifth argument is known as the stride and tells us the space between consecutive vertex
        attributes. Since the next set of position data is located exactly 3 times the size of a float
        away we specify that value as the stride. Note that since we know that the array is tightly
        packed (there is no space between the next vertex attribute value) we could’ve also specified
        the stride as 0 to let OpenGL determine the stride (this only works when values are tightly
        packed). Whenever we have more vertex attributes we have to carefully define the spacing
        between each vertex attribute but we’ll get to see more examples of that later on.
        • The last parameter is of type void* and thus requires that weird cast. This is the offset of
        where the position data begins in the buffer. Since the position data is at the start of the data
        array this value is just 0. We will explore this parameter in more detail later on
    */

    while(!glfwWindowShouldClose(window))
    {
        // input
        processInput(window);

        // rendering goes here
        // color the screen
        glClearColor(0.2f, 0.4f, 0.5f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // 2. use our shader program when we want to render an object
        glUseProgram(shaderProgram);
        glBindVertexArray(VAO); // why do we do this again?
        // 3. now draw the object
        glDrawArrays(GL_TRIANGLES, 0, 3); // draw a triangle, start at index 0 for vertices, and draw 3 vertices

        // check and call events and swap the buffers
        glfwSwapBuffers(window); // two buffer system: used so one buffer is not drawn while it is still being loaded
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) // escape closes window?
        glfwSetWindowShouldClose(window, true);
}