#pragma once

#include <vector>
#include "ComponentTransformation.h"

class CompositeTransformation : public ComponentTransformation
{
private:
    std::vector<ComponentTransformation*> transformations;

public:
    ~CompositeTransformation();

    void addTransformation(ComponentTransformation* transformation);
    glm::mat4 getMatrix() const override;
};