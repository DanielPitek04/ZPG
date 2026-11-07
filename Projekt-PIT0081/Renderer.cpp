#include "Renderer.h"

Renderer::Renderer(GLFWwindow* window, std::vector<Scene*>& scenes, Camera* camera, Light* forestLight)
    : window(window), scenes(scenes), camera(camera), forestLight(forestLight)
{
    glfwSetWindowUserPointer(window, this);
    glfwSetCursorPosCallback(window, Renderer::cursor_callback);
    glfwSetFramebufferSizeCallback(window, Renderer::window_size_callback);
}

void Renderer::cursor_callback(GLFWwindow* window, double xpos, double ypos)
{
    Renderer* renderer = static_cast<Renderer*>(glfwGetWindowUserPointer(window));

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
    {
        if (renderer->firstMouse)
        {
            renderer->lastX = xpos;
            renderer->lastY = ypos;
            renderer->firstMouse = false;
        }

        float xoffset = static_cast<float>(xpos - renderer->lastX);
        float yoffset = static_cast<float>(renderer->lastY - ypos);

        renderer->lastX = xpos;
        renderer->lastY = ypos;

        float sensitivity = 0.005f;
        xoffset *= sensitivity;
        yoffset *= sensitivity;

        renderer->camera->addAngles(-yoffset, xoffset);
    }
    else
    {
        renderer->firstMouse = true;
    }
}

void Renderer::window_size_callback(GLFWwindow* window, int width, int height)
{
    Renderer* renderer = static_cast<Renderer*>(glfwGetWindowUserPointer(window));
    glViewport(0, 0, width, height);
    renderer->camera->updateAspectRatio(width, height);
}

void Renderer::run()
{
    const float cameraSpeed = 3.0f;   
    double lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(window))
    {
        double now = glfwGetTime();
        float deltaTime = static_cast<float>(now - lastTime);
        lastTime = now;
        float distance = cameraSpeed * deltaTime;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, true);
        }

        for (int i = 0; i < scenes.size() && i < 9; ++i)
        {
            int key = GLFW_KEY_1 + i;
            if (glfwGetKey(window, key) == GLFW_PRESS)
            {
                currentSceneIndex = i;
            }
        }

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) { camera->moveForward(distance); }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) { camera->moveBackward(distance); }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) { camera->moveLeft(distance); }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) { camera->moveRight(distance); }

        if (currentSceneIndex == 3)
        {
            float time = static_cast<float>(glfwGetTime());
            float x = 2.0f * cos(time * 0.5f); 
            float z = 2.0f * sin(time * 0.5f); 
            float y = 0.3f * sin(time * 1.5f);

            forestLight->setPosition(glm::vec3(x, y, z));
        }

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        if (currentSceneIndex >= 0 && static_cast<size_t>(currentSceneIndex) < scenes.size())
        {
            scenes[currentSceneIndex]->draw();
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}