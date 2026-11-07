#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <vector>
#include "Scene.h"
#include "DrawableObject.h"
#include "ComponentTransformation.h"
#include "Camera.h"
#include "Light.h"

class Renderer
{
private:
    GLFWwindow* window;
    std::vector<Scene*>& scenes;
    int currentSceneIndex = 0;
    Camera* camera;
    Light* forestLight;

    double lastX = 400.0;
    double lastY = 300.0;
    bool firstMouse = true;

    static void cursor_callback(GLFWwindow* window, double xpos, double ypos);
    static void window_size_callback(GLFWwindow* window, int width, int height);

public:
    Renderer(GLFWwindow* window, std::vector<Scene*>& scenes, Camera* camera, Light* forestLight);
    
    void run();
};