#ifndef TRANSFORMATION_H
#define TRANSFORMATION_H

#include <glm/glm.hpp>

class Transformation
{
public:
    virtual ~Transformation() = default;

    virtual glm::mat4 getMatrix() const = 0;
};

#endif