#include "DynamicRotate.h"

#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>

DynamicRotate::DynamicRotate(float speed, float x, float y, float z): speed(speed), vector(x, y, z) {}

glm::mat4 DynamicRotate::getMatrix() const
{
    float angle = static_cast<float>(glfwGetTime()) * speed;
    return glm::rotate(glm::mat4(1.0f), angle, vector);
}