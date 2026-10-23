#include "DrawableObject.h"

DrawableObject::DrawableObject(Model* model, ShaderProgram* shaderProgram, Transformation* transformation, glm::vec3 color)
    : model(model), shaderProgram(shaderProgram), transformation(transformation), objectColor(color)
{
}

DrawableObject::~DrawableObject() {}

void DrawableObject::setTransformation(Transformation* trans)
{
    transformation = trans;
}

void DrawableObject::setColor(const glm::vec3& color)
{
    objectColor = color;
}

void DrawableObject::draw() const
{
    if (shaderProgram == nullptr || model == nullptr)
    {
        return;
    }

    shaderProgram->useProgram();

    if (transformation != nullptr) 
    {
        shaderProgram->setUniform("modelMatrix", transformation->getMatrix());
    }
    else 
    {
        shaderProgram->setUniform("modelMatrix", glm::mat4(1.0f));
    }

    if (model->hasColor())
    {
        shaderProgram->setUniform("useVertexColor", 1);
    }
    else
    {
        shaderProgram->setUniform("useVertexColor", 0);
    }
    shaderProgram->setUniform("objectColor", objectColor);
    shaderProgram->setUniform("time", static_cast<float>(glfwGetTime()));

    model->draw();
}