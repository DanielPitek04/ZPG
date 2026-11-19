#include "ShaderFactory.h"

void ShaderFactory::createShaders(ShaderManager& sm, Camera* camera)
{
    ambient = sm.createProgram("shaders/shader.vert", "shaders/ambient.frag", camera);
    lambert = sm.createProgram("shaders/shader.vert", "shaders/lambert.frag", camera);
    phong = sm.createProgram("shaders/shader.vert", "shaders/phong.frag", camera);
    blinn = sm.createProgram("shaders/shader.vert", "shaders/blinn.frag", camera);

    texAmbient = sm.createProgram("shaders/texture.vert", "shaders/texture_ambient.frag", camera);
    texLambert = sm.createProgram("shaders/texture.vert", "shaders/texture_lambert.frag", camera);
    texPhong = sm.createProgram("shaders/texture.vert", "shaders/texture_phong.frag", camera);
    texBlinn = sm.createProgram("shaders/texture.vert", "shaders/texture_blinn.frag", camera);

    phongMulti = sm.createProgram("shaders/shader.vert", "shaders/phong_multi.frag", camera);
    phongMultiTree = sm.createProgram("shaders/tree_multi.vert", "shaders/phong_multi_vcol.frag", camera);
    phongMultiClock = sm.createProgram("shaders/clock_multi.vert", "shaders/phong_multi_vcol.frag", camera);
    texPhongMulti = sm.createProgram("shaders/texture.vert", "shaders/texture_phong_multi.frag", camera);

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

ShaderProgram* ShaderFactory::getTexAmbient() const { return texAmbient; }
ShaderProgram* ShaderFactory::getTexLambert() const { return texLambert; }
ShaderProgram* ShaderFactory::getTexPhong() const { return texPhong; }
ShaderProgram* ShaderFactory::getTexBlinn() const { return texBlinn; }

ShaderProgram* ShaderFactory::getPhongMulti() const { return phongMulti; }
ShaderProgram* ShaderFactory::getPhongMultiTree() const { return phongMultiTree; }
ShaderProgram* ShaderFactory::getPhongMultiClock() const { return phongMultiClock; }
ShaderProgram* ShaderFactory::getTexPhongMulti() const { return texPhongMulti; }

ShaderProgram* ShaderFactory::getBasic() const { return basic; }
ShaderProgram* ShaderFactory::getTexture() const { return texture; }
ShaderProgram* ShaderFactory::getTree() const { return tree; }
ShaderProgram* ShaderFactory::getSkybox() const { return skybox; }
ShaderProgram* ShaderFactory::getUI() const { return ui; }