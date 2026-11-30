#pragma once

#include <glm/glm.hpp>

class ShaderProgram;

struct Material
{
    glm::vec3 color = glm::vec3(0.385f, 0.647f, 0.812f);
    float shininess = 32.0f;
    float specularStrength = 0.5f;
    float ambientStrength = 0.1f;
    float uvScale = 1.0f;

    void apply(const ShaderProgram* shaderProgram) const;
};