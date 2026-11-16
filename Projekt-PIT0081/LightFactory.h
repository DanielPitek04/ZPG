#pragma once

#include "Light.h"
#include "ShaderProgram.h"
#include "Scene.h"
#include "Model.h"
#include "Camera.h"

class LightFactory
{
public:
    static void createMainLight(Light* light, ShaderProgram* spAmbient, ShaderProgram* spLambert, ShaderProgram* spPhong, ShaderProgram* spBlinn);
    static void createFireflies(Scene* scene, Model* mSphere, ShaderProgram* spAmbient, int count);
    static Light* createFlashlight(Scene* scene, Camera* camera);
    static void createClassroomLight(Light* classroomLight, ShaderProgram* a, ShaderProgram* l, ShaderProgram* p, ShaderProgram* b);
};