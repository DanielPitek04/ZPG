#pragma once

#include <glad/gl.h>        
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include "Model.h"
#include "ShaderProgram.h"
#include "Transformation.h"
#include "Material.h"
#include "Texture.h"

class DrawableObject 
{
private:
    Model* model;
    ShaderProgram* shaderProgram;
    Transformation* transformation;
    Material material;
    Texture* texture = nullptr;

public:
    DrawableObject(Model* model, ShaderProgram* shaderProgram, Transformation* transformation, glm::vec3 color = glm::vec3(0.385f, 0.647f, 0.812f));
    ~DrawableObject();

    void setTransformation(Transformation* trans);
    void setTexture(Texture* tex) { texture = tex; }
    void setColor(const glm::vec3& color);
    void setMaterial(const Material& m);
    Material& getMaterial();
    void draw() const;
};