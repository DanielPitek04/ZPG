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

class Application 
{
private:
    GLFWwindow* window;

    std::vector<Scene*> scenes;
    int currentSceneIndex;

    std::vector<Model*> models;
    std::vector<ShaderProgram*> shaderPrograms;
    std::vector<Shader*> shaders;
    DrawableObject* loginObj;

public:
    Application();
    ~Application();

    void initialization();
    void createScenes(); 
    void run();
};

#endif