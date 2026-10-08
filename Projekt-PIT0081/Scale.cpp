#include "Scale.h"

#include <glm/gtc/matrix_transform.hpp>

Scale::Scale(float s) : scaleVector(s, s, s) {}

Scale::Scale(float x, float y, float z) : scaleVector(x, y, z) {}

glm::mat4 Scale::getMatrix() const
{
    return glm::scale(glm::mat4(1.0f), scaleVector);
}