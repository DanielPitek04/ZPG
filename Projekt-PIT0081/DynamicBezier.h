#pragma once

#include <vector>
#include <glm/glm.hpp>
#include "ComponentTransformation.h"

class DynamicBezier : public ComponentTransformation
{
private:
    std::vector<glm::vec3> points;
    glm::mat4 A;
    float speed;

    glm::vec3 getBezierTangent(int segIndex, float t) const;

public:
    DynamicBezier(const std::vector<glm::vec3>& points, float speed = 0.4f);

    glm::vec3 getBezierPoint(int segIndex, float t) const;
    glm::mat4 getMatrix() const override;

    void setPoint(int index, const glm::vec3& newPos);
    glm::vec3 getPoint(int index) const;
    int getPointCount() const;
};