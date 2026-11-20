#pragma once

#include "ComponentTransformation.h"
#include <glm/glm.hpp>

class DynamicTranslate : public ComponentTransformation
{
private:
    glm::vec3 center;
    float radius;
    float speed;
    float flySpeed;
    float flyHeight;
    glm::vec3 phase;

public:
    DynamicTranslate(float radius, float speed, float flySpeed, float flyHeight);
    DynamicTranslate(const glm::vec3& centerPos, float maxRadius = 2.0f);

    glm::mat4 getMatrix() const override;
    void setFlyHeight(float h);
};