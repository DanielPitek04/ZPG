#ifndef SCENE_FACTORY_H
#define SCENE_FACTORY_H

#include "Scene.h"
#include "ResourceManager.h"
#include "ShaderManager.h"
#include "Camera.h"
#include "Light.h"
#include <vector>

class SceneFactory
{
public:
    static void createModels(ResourceManager& rm);
    static std::vector<Scene*> createScenes(ResourceManager& rm, ShaderManager& sm, Camera* camera, Light* light, Light* forestLight);
    static void mainSceneLight(Light* light, ShaderProgram* spAmbient, ShaderProgram* spLambert, ShaderProgram* spPhong, ShaderProgram* spBlinn);
    static void forestSceneLight(Light* forestLight, ShaderProgram* spTree, ShaderProgram* spClock, ShaderProgram* spForestLambert);
};

#endif 