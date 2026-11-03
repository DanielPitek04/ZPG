#pragma once

#include "ComponentTransformation.h"

class Scale : public ComponentTransformation
{
private:
    glm::vec3 scaleVector;

public:
    Scale(float s);
    Scale(float x, float y, float z);

    glm::mat4 getMatrix() const override;
};