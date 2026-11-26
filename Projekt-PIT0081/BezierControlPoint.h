#pragma once

#include <glm/glm.hpp>
#include "ComponentTransformation.h"
#include "DynamicBezier.h"

class BezierControlPoint : public ComponentTransformation
{
private:
    DynamicBezier* bezier;
    int index;

public:
    BezierControlPoint(DynamicBezier* bezier, int index);

    glm::mat4 getMatrix() const override;
    void moveTo(const glm::vec3& newPos);
};