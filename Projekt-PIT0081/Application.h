#ifndef APPLICATION_H
#define APPLICATION_H

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <vector>
#include "Scene.h"
#include "Model.h"
#include "ShaderProgram.h"
#include "Shader.h"
#include "DrawableObject.h"
#include "ShaderManager.h"

class Application 
{
private:
    GLFWwindow* window;
    int currentSceneIndex;
    DrawableObject* loginObj;
    std::vector<Scene*> scenes;
    std::vector<Model*> models;
    ShaderManager shaderManager;

    void createModels();

public:
    Application();
    ~Application();

    void initialization();
    void createScenes(); 
    void run();
};

#endif