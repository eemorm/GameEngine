// Dependency Includes
#include <glad/gl.h>
#include <GLFW/glfw3.h>

// CPP Includes
#include <iostream>
#include <fstream>

class Shader
{
    private:
        unsigned int id;
    public:
        Shader(const std::string& vertexPath, const std::string& fragmentPath)
        {
            std::string vertexShaderInitial = "";
            std::string fragmentShaderInitial = "";

            std::ifstream vertexFile(vertexPath);

            std::string line;

            while (std::getline(vertexFile, line))
            {
                vertexShaderInitial += "\n" + line;
            }

            std::ifstream fragmentFile(fragmentPath);

            while (std::getline(fragmentFile, line))
            {
                fragmentShaderInitial += "\n" + line;
            }

            const char* vertexShaderSource = vertexShaderInitial.c_str();
            const char* fragmentShaderSource = fragmentShaderInitial.c_str();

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

            // this is stored in id // create shader program to link the vertex and frag shaders
            id = glCreateProgram();
            glAttachShader(id, vertexShader);
            glAttachShader(id, fragmentShader);
            glLinkProgram(id); // is this the end
            // when used it will be the shader program for all shader and rendering calls from now on
            glDeleteShader(vertexShader); // bye bye
            glDeleteShader(fragmentShader); // u kinda useless now
        }
        ~Shader() {}

        void use() { glUseProgram(id); }
};