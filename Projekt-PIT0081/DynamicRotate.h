#ifndef DYNAMIC_ROTATE_H
#define DYNAMIC_ROTATE_H

#include "Transformation.h"

class DynamicRotate : public Transformation
{
private:
    float speed;
    glm::vec3 vector;

public:
    DynamicRotate(float speed, float x, float y, float z);

    glm::mat4 getMatrix() const override;
};

#endif