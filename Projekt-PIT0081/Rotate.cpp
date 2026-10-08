#include "Rotate.h"

#include <glm/gtc/matrix_transform.hpp>

Rotate::Rotate(float angle, float x, float y, float z) : angle(angle), vector(x, y, z) {}

glm::mat4 Rotate::getMatrix() const
{
    return glm::rotate(glm::mat4(1.0f), angle, vector);
}