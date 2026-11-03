#pragma once

#include "ComponentTransformation.h"

class Translate : public ComponentTransformation
{
private:
    glm::vec3 translation;

public:
    Translate(float x, float y, float z);

    glm::mat4 getMatrix() const override;
};