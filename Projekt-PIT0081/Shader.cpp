#include "Shader.h"
#include <fstream>
#include <iostream>
#include <sstream>

Shader::Shader(GLenum shaderType, const char* filePath) 
{
    shaderID = createShaderFromFile(shaderType, filePath);
}

Shader::~Shader() 
{
    if (shaderID != 0) 
    {
        glDeleteShader(shaderID);
    }
}

GLuint Shader::getID() const 
{
    return shaderID;
}

GLuint Shader::createShaderFromFile(GLenum shaderType, const char* shaderFile) 
{
    GLuint id = glCreateShader(shaderType);
    if (id == 0) 
    {
        std::cout << "Unable to create shader" << std::endl;
        exit(EXIT_FAILURE);
    }

    std::ifstream file(shaderFile);
    if (!file.is_open()) 
    {
        std::cout << "Unable to open file " << shaderFile << std::endl;
        glDeleteShader(id);
        exit(-1);
    }

    std::string shaderCode((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    const char* source = shaderCode.c_str();
    glShaderSource(id, 1, &source, nullptr);
    glCompileShader(id);

    GLint success;
    glGetShaderiv(id, GL_COMPILE_STATUS, &success);
    if (!success) 
    {
        char infoLog[1024];
        glGetShaderInfoLog(id, sizeof(infoLog), nullptr, infoLog);
        std::cout << "Shader compilation failed (" << shaderFile << "):\n" << infoLog << std::endl;
        glDeleteShader(id);
        exit(1);
    }
    return id;
}