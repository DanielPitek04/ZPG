#pragma once

#include "Transformation.h"

class DynamicRotate : public Transformation
{
private:
    float speed;
    glm::vec3 vector;

public:
    DynamicRotate(float speed, float x, float y, float z);

    glm::mat4 getMatrix() const override;
};