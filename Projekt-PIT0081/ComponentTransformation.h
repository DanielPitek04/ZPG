#pragma once

#include <glm/glm.hpp>

class ComponentTransformation
{
public:
    virtual ~ComponentTransformation();

    virtual glm::mat4 getMatrix() const = 0;
};