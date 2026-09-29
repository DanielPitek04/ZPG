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

    float posX, posY, posZ;
    float scale;
    float angle;

public:
    DrawableObject(Model* model, ShaderProgram* shaderProgram);
    ~DrawableObject();

    void setPosition(float x, float y, float z);
    void setScale(float s);
    void setAngle(float a);

    void draw() const;
};

#endif