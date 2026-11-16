#include "Renderer.h"
#include <cmath>

Renderer::Renderer(GLFWwindow* window, std::vector<Scene*>& scenes, Camera* camera, Light* forestLight)
    : window(window), scenes(scenes), forestLight(forestLight), sceneController(window, camera, scenes, currentSceneIndex)
{
    sceneController.initialize();
}

void Renderer::run()
{
    double lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(window))
    {
        double now = glfwGetTime();
        float deltaTime = static_cast<float>(now - lastTime);
        lastTime = now;

        sceneController.processInput(deltaTime);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

        if (currentSceneIndex >= 0 && static_cast<size_t>(currentSceneIndex) < scenes.size())
        {
            scenes[currentSceneIndex]->draw();
        }

        sceneController.processPendingClick();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}