#ifndef TRANSLATE_H
#define TRANSLATE_H

#include "Transformation.h"

class Translate : public Transformation
{
private:
    glm::vec3 translation;

public:
    Translate(float x, float y, float z);

    glm::mat4 getMatrix() const override;
};

#endif