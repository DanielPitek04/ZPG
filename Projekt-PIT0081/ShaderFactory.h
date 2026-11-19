#pragma once

#include "ShaderManager.h"
#include "Camera.h"

class ShaderFactory
{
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
    ShaderProgram* phongMultiTree = nullptr;
    ShaderProgram* phongMultiClock = nullptr;
    ShaderProgram* texPhongMulti = nullptr;

    ShaderProgram* basic = nullptr;
    ShaderProgram* texture = nullptr;
    ShaderProgram* tree = nullptr;
    ShaderProgram* skybox = nullptr;
    ShaderProgram* ui = nullptr;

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
    ShaderProgram* getPhongMultiTree() const;
    ShaderProgram* getPhongMultiClock() const;
    ShaderProgram* getTexPhongMulti() const;

    ShaderProgram* getBasic() const;
    ShaderProgram* getTexture() const;
    ShaderProgram* getTree() const;
    ShaderProgram* getSkybox() const;
    ShaderProgram* getUI() const;
};