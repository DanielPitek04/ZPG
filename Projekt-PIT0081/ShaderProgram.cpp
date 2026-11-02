#include "ShaderProgram.h"
#include "Camera.h"
#include "Light.h"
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

void ShaderProgram::useProgram() const
{
    glUseProgram(id);
}

void ShaderProgram::unuseProgram()
{
    glUseProgram(0);
}

void ShaderProgram::setUniform(const char* name, const glm::mat4& matrix) const
{
    GLint loc = glGetUniformLocation(id, name);
    if (loc != -1)
    {
        glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(matrix));
    }
}

void ShaderProgram::setUniform(const char* name, const glm::mat3& matrix) const
{
    GLint loc = glGetUniformLocation(id, name);
    if (loc != -1)
    {
        glUniformMatrix3fv(loc, 1, GL_FALSE, glm::value_ptr(matrix));
    }
}

void ShaderProgram::setUniform(const char* name, const glm::vec3& vec) const
{
    GLint loc = glGetUniformLocation(id, name);
    if (loc != -1)
    {
        glUniform3fv(loc, 1, glm::value_ptr(vec));
    }
}

void ShaderProgram::setUniform(const char* name, float val) const
{
    GLint loc = glGetUniformLocation(id, name);
    if (loc != -1)
    {
        glUniform1f(loc, val);
    }
}

void ShaderProgram::setUniform(const char* name, int val) const
{
    GLint loc = glGetUniformLocation(id, name);
    if (loc != -1)
    {
        glUniform1i(loc, val);
    }
}

void ShaderProgram::updateCamera(const Camera* camera)
{
    if (camera == nullptr)
    { 
        return;
    }

    useProgram();
    setUniform("viewMatrix", camera->getViewMatrix());
    setUniform("projectionMatrix", camera->getProjectionMatrix());
    setUniform("cameraPosition", camera->getPosition());
    unuseProgram();
}

void ShaderProgram::updateLight(const Light* light)
{
    if (light == nullptr)
    {
        return;
    }

    useProgram();
    setUniform("lightPosition", light->getPosition());
    setUniform("lightColor", light->getColor());
    setUniform("attenuationCoeffs", light->getAttenuation());
    unuseProgram();
}