#ifndef ROTATE_H
#define ROTATE_H

#include "Transformation.h"

class Rotate : public Transformation
{
private:
    float angle;
    glm::vec3 vector;

public:
    Rotate(float angle, float x, float y, float z);

    glm::mat4 getMatrix() const override;
};

#endif