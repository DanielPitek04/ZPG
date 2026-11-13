#pragma once
#include "ShaderManager.h"
#include "Camera.h"
#include "ShaderProgram.h"

class ShaderFactory
{
private:
    ShaderProgram* ambient = nullptr;
    ShaderProgram* lambert = nullptr;
    ShaderProgram* phong = nullptr;
    ShaderProgram* blinn = nullptr;
    ShaderProgram* forestLTree = nullptr;
    ShaderProgram* clockShader = nullptr;
    ShaderProgram* forestLambert = nullptr;
    ShaderProgram* texAmbient = nullptr;
    ShaderProgram* texLambert = nullptr;
    ShaderProgram* texPhong = nullptr;
    ShaderProgram* texBlinn = nullptr;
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
    ShaderProgram* getForestLTree() const;
    ShaderProgram* getClock() const;
    ShaderProgram* getForestLambert() const;
    ShaderProgram* getTexAmbient() const;
    ShaderProgram* getTexLambert() const;
    ShaderProgram* getTexPhong() const;
    ShaderProgram* getTexBlinn() const;
    ShaderProgram* getBasic() const;
    ShaderProgram* getTexture() const;
    ShaderProgram* getTree() const;
    ShaderProgram* getSkybox() const;
    ShaderProgram* getUI() const;
};