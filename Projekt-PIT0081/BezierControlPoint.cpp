#include "BezierControlPoint.h"
#include <glm/gtc/matrix_transform.hpp>

BezierControlPoint::BezierControlPoint(DynamicBezier* bezier, int index) : bezier(bezier), index(index) {}

glm::mat4 BezierControlPoint::getMatrix() const
{
    if (bezier == nullptr)
    {
        return glm::mat4(1.0f);
    }
    return glm::translate(glm::mat4(1.0f), bezier->getPoint(index));
}

void BezierControlPoint::moveTo(const glm::vec3& newPos)
{
    if (bezier != nullptr)
    {
        bezier->setPoint(index, newPos);
    }
}