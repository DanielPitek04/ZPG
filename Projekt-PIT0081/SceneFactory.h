#pragma once

#include <vector>
#include "Scene.h"
#include "ResourceManager.h"
#include "ShaderManager.h"
#include "Camera.h"
#include "Light.h"

class SceneFactory
{
public:
    static std::vector<Scene*> createScenes(ResourceManager& rm, ShaderManager& sm, Camera* camera, Light* light, Light* forestLight, Light* classroomLight);
};