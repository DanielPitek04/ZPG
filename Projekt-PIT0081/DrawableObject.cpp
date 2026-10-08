#include "DrawableObject.h"

DrawableObject::DrawableObject(Model* model, ShaderProgram* shaderProgram, Transformation* transformation)
    : model(model), shaderProgram(shaderProgram), transformation(transformation) {}

DrawableObject::~DrawableObject() {}

void DrawableObject::setTransformation(Transformation* trans)
{
    transformation = trans;
}

void DrawableObject::draw() const
{
    shaderProgram->setShaderProgram();

    if (transformation != nullptr) 
    {
        shaderProgram->setUniform("modelMatrix", transformation->getMatrix());
    }
    else 
    {
        shaderProgram->setUniform("modelMatrix", glm::mat4(1.0f));
    }

    model->draw();
}