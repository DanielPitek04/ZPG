#ifndef COMPOSITE_TRANSFORMATION_H
#define COMPOSITE_TRANSFORMATION_H

#include "Transformation.h"

#include <vector>

class CompositeTransformation : public Transformation
{
private:
    std::vector<Transformation*> transformations;

public:
    ~CompositeTransformation();

    void addTransformation(Transformation* transformation);

    glm::mat4 getMatrix() const override;
};

#endif