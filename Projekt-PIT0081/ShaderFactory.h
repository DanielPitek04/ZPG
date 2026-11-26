#pragma once

#include "ShaderManager.h"
#include "ShaderProgram.h"
#include "Camera.h"

class ShaderFactory
{
public:
    void createShaders(ShaderManager& sm, Camera* camera);

    ShaderProgram* getAmbient() const;
    ShaderProgram* getLambert() const;
    ShaderProgram* getPhong() const;
    ShaderProgram* getBlinn() const;

    ShaderProgram* getTexAmbient() const;
    ShaderProgram* getTexLambert() const;
    ShaderProgram* getTexPhong() const;
    ShaderProgram* getTexBlinn() const;

    ShaderProgram* getPhongMulti() const;
    ShaderProgram* getPhongMultiClock() const;
    ShaderProgram* getTexPhongMulti() const;

    ShaderProgram* getPhongMultiInstanced() const;
    ShaderProgram* getAmbientInstanced() const;
    ShaderProgram* getPhongMultiTreeInstanced() const;
    ShaderProgram* getTreeInstanced() const;
    ShaderProgram* getTexPhongMultiInstanced() const;

    ShaderProgram* getBasic() const;
    ShaderProgram* getSkybox() const;
    ShaderProgram* getUI() const;

private:
    ShaderProgram* ambient = nullptr;
    ShaderProgram* lambert = nullptr;
    ShaderProgram* phong = nullptr;
    ShaderProgram* blinn = nullptr;

    ShaderProgram* texAmbient = nullptr;
    ShaderProgram* texLambert = nullptr;
    ShaderProgram* texPhong = nullptr;
    ShaderProgram* texBlinn = nullptr;

    ShaderProgram* phongMulti = nullptr;
    ShaderProgram* phongMultiClock = nullptr;
    ShaderProgram* texPhongMulti = nullptr;

    ShaderProgram* phongMultiInstanced = nullptr;
    ShaderProgram* ambientInstanced = nullptr;
    ShaderProgram* phongMultiTreeInstanced = nullptr;
    ShaderProgram* treeInstanced = nullptr;
    ShaderProgram* texPhongMultiInstanced = nullptr;

    ShaderProgram* basic = nullptr;
    ShaderProgram* skybox = nullptr;
    ShaderProgram* ui = nullptr;
};