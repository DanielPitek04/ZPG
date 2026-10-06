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

void ShaderProgram::setUniform(const char* name, const glm::mat4& matrix) const
{
    GLint loc = glGetUniformLocation(id, name);
    if (loc != -1)
    {
        glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(matrix));
    }
}