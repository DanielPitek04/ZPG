#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <vector>
#include "Scene.h"
#include "Camera.h"
#include "Light.h"
#include "SceneController.h"

class Renderer
{
private:
    GLFWwindow* window;
    std::vector<Scene*>& scenes;
    int currentSceneIndex = 0;
    Light* forestLight;

    SceneController sceneController;

public:
    Renderer(GLFWwindow* window, std::vector<Scene*>& scenes, Camera* camera, Light* forestLight);
    void run();
};