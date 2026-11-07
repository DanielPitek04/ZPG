#include "DynamicTranslate.h"
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

DynamicTranslate::DynamicTranslate(float radius, float speed, float flySpeed, float flyHeight)
    : radius(radius), speed(speed), flySpeed(flySpeed), flyHeight(flyHeight) {
}

glm::mat4 DynamicTranslate::getMatrix() const
{
    float time = static_cast<float>(glfwGetTime());

    float x = radius * cos(time * speed);
    float z = radius * sin(time * speed);
    float y = flyHeight * sin(time * flySpeed);

    return glm::translate(glm::mat4(1.0f), glm::vec3(x, y, z));
}