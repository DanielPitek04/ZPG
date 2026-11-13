#include "DrawableObject.h"
#include <GLFW/glfw3.h>

DrawableObject::DrawableObject(Model* model, ShaderProgram* shaderProgram, ComponentTransformation* transformation, glm::vec3 color)
    : model(model), shaderProgram(shaderProgram), transformation(transformation), texture(nullptr), id(0), isHighlighted(false)
{
    material.color = color;
}

DrawableObject::~DrawableObject() {}

void DrawableObject::setTexture(Texture* tex)
{
    texture = tex;
}

void DrawableObject::setTransformation(ComponentTransformation* trans)
{
    transformation = trans;
}

void DrawableObject::setColor(const glm::vec3& color)
{
    material.color = color;
}

void DrawableObject::setMaterial(const Material& m)
{
    material = m;
}

void DrawableObject::setID(int newId)
{
    id = newId;
}

void DrawableObject::setHighlighted(bool hl)
{
    isHighlighted = hl;
}

Material& DrawableObject::getMaterial()
{
    return material;
}

Model* DrawableObject::getModel() const
{
    return model;
}

ShaderProgram* DrawableObject::getShaderProgram() const
{
    return shaderProgram;
}

Texture* DrawableObject::getTexture() const
{
    return texture;
}

ComponentTransformation* DrawableObject::getTransformation() const
{
    return transformation;
}

int DrawableObject::getID() const
{
    return id;
}

bool DrawableObject::getHighlighted() const
{
    return isHighlighted;
}

void DrawableObject::draw() const
{
    if (shaderProgram == nullptr || model == nullptr)
    {
        return;
    }

    shaderProgram->useProgram();


    if (isHighlighted)
    {
        shaderProgram->setUniform("u_isHighlighted", 1);
    }
    else
    {
        shaderProgram->setUniform("u_isHighlighted", 0);
    }

    if (texture != nullptr)
    {
        texture->bind(0);
        shaderProgram->setUniform("textureUnitID", 0);
    }

    material.apply(shaderProgram);

    if (model->hasColor())
    {
        shaderProgram->setUniform("useVertexColor", 1);
    }
    else
    {
        shaderProgram->setUniform("useVertexColor", 0);
    }

    glm::mat4 modelMatrix(1.0f);
    if (transformation != nullptr)
    {
        modelMatrix = transformation->getMatrix();
    }
    shaderProgram->setUniform("modelMatrix", modelMatrix);

    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(modelMatrix)));
    shaderProgram->setUniform("normalMatrix", normalMatrix);

    shaderProgram->setUniform("time", static_cast<float>(glfwGetTime()));

    model->draw();
}