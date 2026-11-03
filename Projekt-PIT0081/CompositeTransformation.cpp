#include "CompositeTransformation.h"

CompositeTransformation::~CompositeTransformation()
{
    for (auto transformation : transformations)
    {
        delete transformation;
    }

    transformations.clear();
}

void CompositeTransformation::addTransformation(ComponentTransformation* transformation)
{
    transformations.push_back(transformation);
}

glm::mat4 CompositeTransformation::getMatrix() const
{
    glm::mat4 result(1.0f);

    for (auto transformation : transformations)
    {
        result *= transformation->getMatrix();
    }

    return result;
}