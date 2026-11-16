#include "ShaderProgram.h"
#include "Shader.h"
#include "Camera.h"
#include "Light.h"
#include "Subject.h"
#include <iostream>
#include <glm/gtc/type_ptr.hpp>

ShaderProgram::ShaderProgram(Shader* vertexShader, Shader* fragmentShader) : id(0)
{
    if (vertexShader == nullptr || fragmentShader == nullptr)
    {
        std::cerr << "Invalid shader pointer." << std::endl;
        return;
    }

    id = glCreateProgram();

    if (id == 0)
    {
        std::cerr << "Unable to create shader program." << std::endl;
        return;
    }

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

    GLuint blockIndex = glGetUniformBlockIndex(id, "LightBuffer");
    if (blockIndex != GL_INVALID_INDEX)
    {
        glUniformBlockBinding(id, blockIndex, 0);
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

void ShaderProgram::setUniform(const char* name, const glm::vec4& vec) const
{
    GLint loc = glGetUniformLocation(id, name);
    if (loc != -1)
    {
        glUniform4fv(loc, 1, glm::value_ptr(vec));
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
    useProgram();
    setUniform("viewMatrix", camera->getViewMatrix());
    setUniform("projectionMatrix", camera->getProjectionMatrix());
    setUniform("cameraPosition", camera->getPosition());
    unuseProgram();
}

void ShaderProgram::updateLight(const Light* light)
{
    useProgram();
    setUniform("lightPosition", light->getPosition());
    setUniform("lightColor", light->getColor());
    setUniform("attenuationCoeffs", light->getAttenuation());
    unuseProgram();
}

void ShaderProgram::notifySubject(const Subject* subject)
{
    const Camera* camera = dynamic_cast<const Camera*>(subject);
    if (camera != nullptr)
    {
        updateCamera(camera);
        return;
    }

    const Light* light = dynamic_cast<const Light*>(subject);
    if (light != nullptr)
    {
        updateLight(light);
    }
}