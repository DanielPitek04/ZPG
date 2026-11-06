#pragma once

#include <vector>
#include "Scene.h"
#include "ResourceManager.h"
#include "ShaderManager.h"
#include "Camera.h"
#include "Light.h"
#include "Texture.h"

class SceneFactory
{
public:
    static void createModels(ResourceManager& rm);
    static std::vector<Texture*> createTextures(ResourceManager& rm);
    static void mainSceneLight(Light* light, ShaderProgram* spAmbient, ShaderProgram* spLambert, ShaderProgram* spPhong, ShaderProgram* spBlinn);
    static void forestSceneLight(Light* forestLight, ShaderProgram* spTree, ShaderProgram* spClock, ShaderProgram* spForestLambert);
	static void classroomSceneLight(Light* classroomLight, ShaderProgram* a, ShaderProgram* l, ShaderProgram* p, ShaderProgram* b);
    static std::vector<Scene*> createScenes(ResourceManager& rm, ShaderManager& sm, Camera* camera, Light* light, Light* forestLight, Light* classroomLight);
};