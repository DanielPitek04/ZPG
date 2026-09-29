#include "ShaderProgram.h"
#include <iostream>

ShaderProgram::ShaderProgram(Shader* vertexShader, Shader* fragmentShader) : id(0) 
{
    id = glCreateProgram();
    glAttachShader(id, vertexShader->getID());
    glAttachShader(id, fragmentShader->getID());
    glLinkProgram(id);

    GLint success;
    glGetProgramiv(id, GL_LINK_STATUS, &success);
    if (!success) 
    {
        char infoLog[1024];
        glGetProgramInfoLog(id, sizeof(infoLog), nullptr, infoLog);
        std::cout << "Shader Program linking failed:\n" << infoLog << std::endl;
    }
}

ShaderProgram::~ShaderProgram() 
{
    if (id != 0) 
    {
        glDeleteProgram(id);
    }
}

bool ShaderProgram::setShaderProgram() 
{
    glUseProgram(id);
    return true;
}

void ShaderProgram::useProgram() const 
{
    glUseProgram(id);
}

GLuint ShaderProgram::getID() const 
{
    return id;
}

void ShaderProgram::setUniform(const char* name, float value) const
{
    GLint loc = glGetUniformLocation(id, name);
    if (loc != -1) 
    {
        glUniform1f(loc, value);
    }
}

void ShaderProgram::setUniform(const char* name, float x, float y, float z) const
{
    GLint loc = glGetUniformLocation(id, name);
    if (loc != -1)
    {
        glUniform3f(loc, x, y, z);
    }
}

void ShaderProgram::setUniform(const char* name, int value) const
{
    GLint loc = glGetUniformLocation(id, name);
    if (loc != -1) 
    {
        glUniform1i(loc, value);
    }
}