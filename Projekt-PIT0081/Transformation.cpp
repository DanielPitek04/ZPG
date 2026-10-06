#include "Transformation.h"

Transformation::Transformation()
{
    reset(); 
}
Transformation::~Transformation() {}

void Transformation::reset()
{
    modelMatrix = glm::mat4(1.0f);
}

void Transformation::translate(float x, float y, float z)
{
    modelMatrix = glm::translate(modelMatrix, glm::vec3(x, y, z));
}

void Transformation::rotate(float angle, float x, float y, float z)
{
    modelMatrix = glm::rotate(modelMatrix, angle, glm::vec3(x, y, z));
}

void Transformation::scale(float s)
{
    modelMatrix = glm::scale(modelMatrix, glm::vec3(s));
}

glm::mat4 Transformation::getMatrix() const
{
    return modelMatrix;
}