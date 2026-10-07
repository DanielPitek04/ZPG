#include "Renderer.h"

Renderer::Renderer(GLFWwindow* window, std::vector<Scene*>& scenes, int& currentSceneIndex, DrawableObject* loginObj)
    : window(window), scenes(scenes), currentSceneIndex(currentSceneIndex), loginObj(loginObj) {
}

void Renderer::run()
{
    double lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(window))
    {
        double currentTime = glfwGetTime();
        float deltaTime = static_cast<float>(currentTime - lastTime);
        lastTime = currentTime;

        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
        {
            currentSceneIndex = 0;
        }
        if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
        {
            currentSceneIndex = 1;
        }
        if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
        {
            currentSceneIndex = 2;
        }
        if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS)
        {
            currentSceneIndex = 3;
        }
        if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS)
        {
            currentSceneIndex = 4;
        }
        if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS)
        {
            currentSceneIndex = 5;
        }

        if (currentSceneIndex == 3 && loginObj != nullptr)
        {
            static float currentAngle = 0.0f;
            currentAngle += 1.0f * deltaTime;
            loginObj->setAngle(currentAngle);
        }

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        if (!scenes.empty() && currentSceneIndex < scenes.size())
        {
            scenes[currentSceneIndex]->draw();
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}