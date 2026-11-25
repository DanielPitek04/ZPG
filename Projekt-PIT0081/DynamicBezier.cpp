#include "DynamicBezier.h"
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

DynamicBezier::DynamicBezier(const std::vector<glm::vec3>& points, float speed)
    : points(points), speed(speed)
{
    A = glm::mat4(
        glm::vec4(-1.0f, 3.0f, -3.0f, 1.0f),
        glm::vec4(3.0f, -6.0f, 3.0f, 0.0f),
        glm::vec4(-3.0f, 3.0f, 0.0f, 0.0f),
        glm::vec4(1.0f, 0.0f, 0.0f, 0.0f)
    );
}

glm::vec3 DynamicBezier::getBezierPoint(int segIndex, float t) const
{
    int i = segIndex * 3;
    glm::mat4x3 B(
        points[i],
        points[i + 1],
        points[i + 2],
        points[i + 3]
    );

    glm::vec4 parameters = glm::vec4(t * t * t, t * t, t, 1.0f);
    glm::vec3 p = parameters * A * glm::transpose(B);
    return p;
}

glm::vec3 DynamicBezier::getBezierTangent(int segIndex, float t) const
{
    int i = segIndex * 3;
    glm::mat4x3 B(
        points[i],
        points[i + 1],
        points[i + 2],
        points[i + 3]
    );

    glm::vec4 dParameters = glm::vec4(3.0f * t * t, 2.0f * t, 1.0f, 0.0f);
    glm::vec3 tangent = dParameters * A * glm::transpose(B);
    return tangent;
}

glm::mat4 DynamicBezier::getMatrix() const
{
    int segments = (int)((points.size() - 1) / 3);
    if (segments <= 0)
    {
        return glm::mat4(1.0f);
    }

    float maxT = (float)segments;
    float time = (float)glfwGetTime() * speed;

    float cycle = std::fmod(time, 2.0f * maxT);
    float totalT = 0.0f;
    float dir = 1.0f;
    if (cycle <= maxT)
    {
        totalT = cycle;
        dir = 1.0f;
    }
    else
    {
        totalT = 2.0f * maxT - cycle;
        dir = -1.0f;
    }

    int segIndex = (int)totalT;
    if (segIndex >= segments)
    {
        segIndex = segments - 1;
    }

    float t = totalT - (float)segIndex;
    glm::vec3 p = getBezierPoint(segIndex, t);
    glm::vec3 tangent = getBezierTangent(segIndex, t) * dir;

    glm::mat4 model = glm::translate(glm::mat4(1.0f), p);

    if (glm::length(glm::vec2(tangent.x, tangent.z)) > 0.0001f)
    {
        float angle = std::atan2(tangent.x, tangent.z);
        model = glm::rotate(model, angle, glm::vec3(0.0f, 1.0f, 0.0f));
    }

    return model;
}

void DynamicBezier::setPoint(int index, const glm::vec3& newPos)
{
    if (index >= 0 && index < static_cast<int>(points.size()))
    {
        points[index] = newPos;
    }
}

glm::vec3 DynamicBezier::getPoint(int index) const
{
    if (index >= 0 && index < static_cast<int>(points.size()))
    {
        return points[index];
    }
    return glm::vec3(0.0f);
}

int DynamicBezier::getPointCount() const
{
    return static_cast<int>(points.size());
}