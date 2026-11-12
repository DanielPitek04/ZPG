#pragma once

#include "ComponentTransformation.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class ParametricMove : public ComponentTransformation
{
private:
    glm::vec3 pointA;
    glm::vec3 pointB;
    float speed;
    mutable float t;
    mutable int direction;
    mutable float lastTime;

public:
    ParametricMove(glm::vec3 a, glm::vec3 b, float moveSpeed = 0.5f);

    glm::mat4 getMatrix() const override;
};