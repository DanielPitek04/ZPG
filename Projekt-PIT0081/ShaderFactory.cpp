#include "ShaderFactory.h"

void ShaderFactory::createShaders(ShaderManager& sm, Camera* camera)
{
    ambient = sm.createProgram("shaders/vert/shader.vert", "shaders/frag/ambient.frag", camera);
    lambert = sm.createProgram("shaders/vert/shader.vert", "shaders/frag/lambert.frag", camera);
    phong = sm.createProgram("shaders/vert/shader.vert", "shaders/frag/phong.frag", camera);
    blinn = sm.createProgram("shaders/vert/shader.vert", "shaders/frag/blinn.frag", camera);

    texAmbient = sm.createProgram("shaders/vert/texture.vert", "shaders/frag/texture_ambient.frag", camera);
    texLambert = sm.createProgram("shaders/vert/texture.vert", "shaders/frag/texture_lambert.frag", camera);
    texPhong = sm.createProgram("shaders/vert/texture.vert", "shaders/frag/texture_phong.frag", camera);
    texBlinn = sm.createProgram("shaders/vert/texture.vert", "shaders/frag/texture_blinn.frag", camera);

    phongMulti = sm.createProgram("shaders/vert/shader.vert", "shaders/frag/phong_multi.frag", camera);
    phongMultiClock = sm.createProgram("shaders/vert/clock_multi.vert", "shaders/frag/phong_multi_vcol.frag", camera);
    texPhongMulti = sm.createProgram("shaders/vert/texture.vert", "shaders/frag/texture_phong_multi.frag", camera);

    phongMultiInstanced = sm.createProgram("shaders/vert/shader_instanced.vert", "shaders/frag/phong_multi.frag", camera);
    ambientInstanced = sm.createProgram("shaders/vert/shader_instanced.vert", "shaders/frag/ambient.frag", camera);
    phongMultiTreeInstanced = sm.createProgram("shaders/vert/tree_multi_instanced.vert", "shaders/frag/phong_multi_vcol.frag", camera);
    treeInstanced = sm.createProgram("shaders/vert/tree_instanced.vert", "shaders/frag/tree.frag", camera);
    texPhongMultiInstanced = sm.createProgram("shaders/vert/texture_instanced.vert", "shaders/frag/texture_phong_multi.frag", camera);

    basic = sm.createProgram("shaders/vert/basic.vert", "shaders/frag/basic.frag", camera);
    skybox = sm.createProgram("shaders/vert/skybox.vert", "shaders/frag/skybox.frag", camera);

    ui = sm.createProgram("shaders/vert/basic.vert", "shaders/frag/basic.frag");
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
ShaderProgram* ShaderFactory::getPhongMultiClock() const { return phongMultiClock; }
ShaderProgram* ShaderFactory::getTexPhongMulti() const { return texPhongMulti; }

ShaderProgram* ShaderFactory::getPhongMultiInstanced() const { return phongMultiInstanced; }
ShaderProgram* ShaderFactory::getAmbientInstanced() const { return ambientInstanced; }
ShaderProgram* ShaderFactory::getPhongMultiTreeInstanced() const { return phongMultiTreeInstanced; }
ShaderProgram* ShaderFactory::getTreeInstanced() const { return treeInstanced; }
ShaderProgram* ShaderFactory::getTexPhongMultiInstanced() const { return texPhongMultiInstanced; }

ShaderProgram* ShaderFactory::getBasic() const { return basic; }
ShaderProgram* ShaderFactory::getSkybox() const { return skybox; }
ShaderProgram* ShaderFactory::getUI() const { return ui; }