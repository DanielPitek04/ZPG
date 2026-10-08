#ifndef DRAWABLE_OBJECT_H
#define DRAWABLE_OBJECT_H

#include "Model.h"
#include "ShaderProgram.h"
#include "Transformation.h"

class DrawableObject 
{
private:
    Model* model;
    ShaderProgram* shaderProgram;
    Transformation* transformation;

public:
    DrawableObject(Model* model, ShaderProgram* shaderProgram, Transformation* transformation = nullptr);
    ~DrawableObject();

    void setTransformation(Transformation* trans);

    void draw() const;
};

#endif