#include "ShaderFactory.h"

void ShaderFactory::createShaders(ShaderManager& sm, Camera* camera)
{
    ambient = sm.createProgram("shaders/shader.vert", "shaders/ambient.frag", camera);
    lambert = sm.createProgram("shaders/shader.vert", "shaders/lambert.frag", camera);
    phong = sm.createProgram("shaders/shader.vert", "shaders/phong.frag", camera);
    blinn = sm.createProgram("shaders/shader.vert", "shaders/blinn.frag", camera);

    forestLTree = sm.createProgram("shaders/tree.vert", "shaders/lambert_tree.frag", camera);
    clockShader = sm.createProgram("shaders/clock.vert", "shaders/clock.frag", camera);
    forestLambert = sm.createProgram("shaders/shader.vert", "shaders/lambert.frag", camera);

    texAmbient = sm.createProgram("shaders/texture.vert", "shaders/texture_ambient.frag", camera);
    texLambert = sm.createProgram("shaders/texture.vert", "shaders/texture_lambert.frag", camera);
    texPhong = sm.createProgram("shaders/texture.vert", "shaders/texture_phong.frag", camera);
    texBlinn = sm.createProgram("shaders/texture.vert", "shaders/texture_blinn.frag", camera);

    basic = sm.createProgram("shaders/basic.vert", "shaders/basic.frag", camera);
    texture = sm.createProgram("shaders/texture.vert", "shaders/texture.frag", camera);
    tree = sm.createProgram("shaders/tree.vert", "shaders/tree.frag", camera);
    skybox = sm.createProgram("shaders/skybox.vert", "shaders/skybox.frag", camera);

    ui = sm.createProgram("shaders/basic.vert", "shaders/basic.frag");
    ui->useProgram();
    ui->setUniform("viewMatrix", glm::mat4(1.0f));
    ui->setUniform("projectionMatrix", glm::mat4(1.0f));
    ui->unuseProgram();
}

ShaderProgram* ShaderFactory::getAmbient() const { return ambient; }
ShaderProgram* ShaderFactory::getLambert() const { return lambert; }
ShaderProgram* ShaderFactory::getPhong() const { return phong; }
ShaderProgram* ShaderFactory::getBlinn() const { return blinn; }
ShaderProgram* ShaderFactory::getForestLTree() const { return forestLTree; }
ShaderProgram* ShaderFactory::getClock() const { return clockShader; }
ShaderProgram* ShaderFactory::getForestLambert() const { return forestLambert; }
ShaderProgram* ShaderFactory::getTexAmbient() const { return texAmbient; }
ShaderProgram* ShaderFactory::getTexLambert() const { return texLambert; }
ShaderProgram* ShaderFactory::getTexPhong() const { return texPhong; }
ShaderProgram* ShaderFactory::getTexBlinn() const { return texBlinn; }
ShaderProgram* ShaderFactory::getBasic() const { return basic; }
ShaderProgram* ShaderFactory::getTexture() const { return texture; }
ShaderProgram* ShaderFactory::getTree() const { return tree; }
ShaderProgram* ShaderFactory::getSkybox() const { return skybox; }
ShaderProgram* ShaderFactory::getUI() const { return ui; }