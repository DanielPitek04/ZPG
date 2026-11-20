#include "DynamicTranslate.h"
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <cstdlib>
#include <cmath>

DynamicTranslate::DynamicTranslate(float radius, float speed, float flySpeed, float flyHeight)
    : center(0.0f), radius(radius), speed(speed), flySpeed(flySpeed), flyHeight(flyHeight), phase(0.0f) {}

DynamicTranslate::DynamicTranslate(const glm::vec3& centerPos, float maxRadius) : center(centerPos)
{
    auto randFloat = [](float min, float max) {
        return min + static_cast<float>(rand()) / RAND_MAX * (max - min);
    };

    radius = randFloat(0.3f, maxRadius);
    speed = randFloat(0.2f, 0.5f);
    flySpeed = randFloat(0.4f, 0.9f);
    flyHeight = randFloat(0.05f, 0.2f);
    phase = glm::vec3(randFloat(0.0f, 6.28f), randFloat(0.0f, 6.28f), randFloat(0.0f, 6.28f));
}

glm::mat4 DynamicTranslate::getMatrix() const
{
    float time = static_cast<float>(glfwGetTime());

    float x = center.x + radius * std::cos(time * speed + phase.x);
    float y = center.y + flyHeight * std::sin(time * flySpeed + phase.y);
    float z = center.z + radius * std::sin(time * speed + phase.z);

    return glm::translate(glm::mat4(1.0f), glm::vec3(x, y, z));
}

void DynamicTranslate::setFlyHeight(float h)
{
    flyHeight = h;
}