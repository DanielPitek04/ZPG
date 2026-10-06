#ifndef RENDERER_H
#define RENDERER_H

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <vector>
#include "Scene.h"
#include "DrawableObject.h"

class Renderer
{
private:
    GLFWwindow* window;
    std::vector<Scene*>& scenes;
    int& currentSceneIndex;
    DrawableObject* loginObj;

public:
    Renderer(GLFWwindow* window, std::vector<Scene*>& scenes, int& currentSceneIndex, DrawableObject* loginObj);

    void run();
};

#endif