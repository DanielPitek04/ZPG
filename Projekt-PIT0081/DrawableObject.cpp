#include "DrawableObject.h"

DrawableObject::DrawableObject(Model* model, ShaderProgram* shaderProgram, ComponentTransformation* transformation, glm::vec3 color)
    : model(model), shaderProgram(shaderProgram), transformation(transformation)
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

void DrawableObject::draw() const
{
    if (shaderProgram == nullptr || model == nullptr)
    {
        return;
    }

    shaderProgram->useProgram();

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