#pragma once

#include <vector>
#include "Scene.h"
#include "ResourceManager.h"
#include "ShaderManager.h"
#include "ShaderFactory.h"
#include "Camera.h"
#include "Light.h"
#include "CompositeTransformation.h"
#include "Texture.h"

class SceneFactory
{
public:
    static CompositeTransformation* createLoginHUD();
    static std::vector<Scene*> createScenes(ResourceManager& rm, ShaderManager& sm, Camera* camera, Light* light, Light* classroomLight);

private:
    static Scene* createScene1(ResourceManager& rm, ShaderFactory& shaderFactory, CompositeTransformation* tLoginHUD);
    static Scene* createScene2(ResourceManager& rm, ShaderFactory& shaderFactory, CompositeTransformation* tLoginHUD);
    static Scene* createScene3(ResourceManager& rm, ShaderFactory& shaderFactory, CompositeTransformation* tLoginHUD);
    static Scene* createScene4(ResourceManager& rm, ShaderFactory& shaderFactory, Camera* camera, const std::vector<Texture*>& sceneTextures, CompositeTransformation* tLoginHUD);
    static Scene* createScene5(ResourceManager& rm, ShaderFactory& shaderFactory, const std::vector<Texture*>& sceneTextures, CompositeTransformation* tLoginHUD);
    static Scene* createScene6(ResourceManager& rm, ShaderFactory& shaderFactory, CompositeTransformation* tLoginHUD);
    static Scene* createScene7(ResourceManager& rm, ShaderFactory& shaderFactory, const std::vector<Texture*>& sceneTextures, CompositeTransformation* tLoginHUD);
    static Scene* createScene8(ResourceManager& rm, ShaderFactory& shaderFactory, const std::vector<Texture*>& sceneTextures, CompositeTransformation* tLoginHUD);
    static Scene* createScene9(ResourceManager& rm, ShaderFactory& shaderFactory, const std::vector<Texture*>& sceneTextures, CompositeTransformation* tLoginHUD);
};