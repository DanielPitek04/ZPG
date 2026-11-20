#pragma once

#include "Scene.h"
#include "Model.h"
#include "ShaderProgram.h"
#include "Camera.h"
#include "Light.h"
#include "Texture.h"

class LightFactory
{
public:
    static void createMainLight(Light* light, ShaderProgram* spAmbient, ShaderProgram* spLambert, ShaderProgram* spPhong, ShaderProgram* spBlinn);
    static void createFireflies(Scene* scene, Model* mFirefly, ShaderProgram* spFirefly, int count, Texture* fireflyTex = nullptr);
    static void createCrystalLights(Scene* scene, Model* mCrystal, ShaderProgram* spCrystal, int count, Texture* crystalTex = nullptr);
    static Light* createFlashlight(Scene* scene, Camera* camera);
    static void createClassroomLight(Light* classroomLight, ShaderProgram* a, ShaderProgram* l, ShaderProgram* p, ShaderProgram* b);
};