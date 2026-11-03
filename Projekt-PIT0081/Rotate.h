#pragma once

#include "ComponentTransformation.h"

class Rotate : public ComponentTransformation
{
private:
    float angle;
    glm::vec3 vector;

public:
    Rotate(float angle, float x, float y, float z);

    glm::mat4 getMatrix() const override;
};