#ifndef RENDERER_H
#define RENDERER_H

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <vector>
#include "Scene.h"
#include "DrawableObject.h"
#include "Transformation.h"

class Renderer
{
private:
    GLFWwindow* window;
    std::vector<Scene*>& scenes;
    int& currentSceneIndex;

public:
    Renderer(GLFWwindow* window, std::vector<Scene*>& scenes, int& currentSceneIndex);

    void run();
};

#endif