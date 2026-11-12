#pragma once

#include <glad/gl.h>        
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include "Model.h"
#include "ShaderProgram.h"
#include "ComponentTransformation.h"
#include "Material.h"
#include "Texture.h"

class DrawableObject 
{
private:
    Model* model;
    ShaderProgram* shaderProgram;
    ComponentTransformation* transformation;
    Material material;
    Texture* texture = nullptr;
    int id = 0;

public:
    DrawableObject(Model* model, ShaderProgram* shaderProgram, ComponentTransformation* transformation, glm::vec3 color = glm::vec3(0.385f, 0.647f, 0.812f));
    ~DrawableObject();

    void setTransformation(ComponentTransformation* trans);
    void setMaterial(const Material& m);
    void setTexture(Texture* tex);
    void setColor(const glm::vec3& color);

    void setID(int newId) { id = newId; }
    int getID() const { return id; }

    Material& getMaterial();
    Model* getModel() const;
    ShaderProgram* getShaderProgram() const;
    Texture* getTexture() const;

    void draw() const;
};