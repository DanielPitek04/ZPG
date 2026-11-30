#include "Material.h"
#include "ShaderProgram.h"

void Material::apply(const ShaderProgram* shaderProgram) const
{
    shaderProgram->setUniform("objectColor", color);
    shaderProgram->setUniform("shininess", shininess);
    shaderProgram->setUniform("specularStrength", specularStrength);
    shaderProgram->setUniform("ambientStrength", ambientStrength);
    shaderProgram->setUniform("uvScale", uvScale);
}