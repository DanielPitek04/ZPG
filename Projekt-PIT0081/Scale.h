#ifndef SCALE_H
#define SCALE_H

#include "Transformation.h"

class Scale : public Transformation
{
private:
    glm::vec3 scaleVector;

public:
    Scale(float s);
    Scale(float x, float y, float z);

    glm::mat4 getMatrix() const override;
};

#endif