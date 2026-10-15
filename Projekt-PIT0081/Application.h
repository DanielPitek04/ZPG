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
#include "Camera.h"
#include "ResourceManager.h"

class Application
{
private:
    GLFWwindow* window;
    int currentSceneIndex;
    std::vector<Scene*> scenes;
	ResourceManager resourceManager;
    ShaderManager shaderManager;
    Camera* camera;

    void createModels();

public:
    Application();
    ~Application();

    void initialization();
    void createScenes();
    void run();
};
#endif