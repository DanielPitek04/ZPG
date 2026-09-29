#include "DrawableObject.h"

DrawableObject::DrawableObject(Model* model, ShaderProgram* shaderProgram)
    : model(model), shaderProgram(shaderProgram), posX(0.0f), posY(0.0f), posZ(0.0f), scale(1.0f), angle(0.0f)
{
    transformation = new Transformation();
}

DrawableObject::~DrawableObject()
{
    delete transformation;
}

void DrawableObject::setPosition(float x, float y, float z) { posX = x; posY = y; posZ = z; }
void DrawableObject::setScale(float s) { scale = s; }
void DrawableObject::setAngle(float a) { angle = a; }

void DrawableObject::draw() const
{
    shaderProgram->setShaderProgram();

    shaderProgram->setUniform("u_translate", posX, posY, posZ);
    shaderProgram->setUniform("u_scale", scale);
    shaderProgram->setUniform("u_angle", angle);

    model->draw();
}