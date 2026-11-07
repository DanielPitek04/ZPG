#pragma once

#include "ComponentTransformation.h"
#include <glm/glm.hpp>

class DynamicTranslate : public ComponentTransformation
{
private:
    float radius;
    float speed;
    float flySpeed;
    float flyHeight;

public:
    DynamicTranslate(float radius, float speed, float flySpeed, float flyHeight);

    glm::mat4 getMatrix() const override;
};