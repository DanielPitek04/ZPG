#include "DrawableObject.h"

DrawableObject::DrawableObject(Model* model, ShaderProgram* shaderProgram, Transformation* transformation, glm::vec3 color)
    : model(model), shaderProgram(shaderProgram), transformation(transformation), objectColor(color) {}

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

    glm::mat4 modelMatrix(1.0f);
    if (transformation != nullptr)
    {
        modelMatrix = transformation->getMatrix();
    }
    shaderProgram->setUniform("modelMatrix", modelMatrix);

    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(modelMatrix)));
    shaderProgram->setUniform("normalMatrix", normalMatrix);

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