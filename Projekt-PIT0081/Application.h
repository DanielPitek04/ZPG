#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <vector>
#include "Scene.h"
#include "ResourceManager.h"
#include "ShaderManager.h"
#include "Camera.h"
#include "Light.h"

class Application
{
private:
    GLFWwindow* window;
    std::vector<Scene*> scenes;
    ResourceManager resourceManager;
    ShaderManager shaderManager;
    Camera* camera;
    Light* light;
    Light* forestLight;
	Light* classroomLight;

public:
    Application();
    ~Application();

    void initialization();
    void createScenes();
    void run();
};