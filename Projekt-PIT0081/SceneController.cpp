#include "SceneController.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cstdio>

SceneController::SceneController(GLFWwindow* window, Camera* camera, std::vector<Scene*>& scenes, int& currentSceneIndex)
    : window(window), camera(camera), scenes(scenes), currentSceneIndex(currentSceneIndex) {}

void SceneController::initialize()
{
    glfwSetWindowUserPointer(window, this);
    glfwSetCursorPosCallback(window, SceneController::cursor_callback);
    glfwSetMouseButtonCallback(window, SceneController::mouse_button_callback);
    glfwSetFramebufferSizeCallback(window, SceneController::window_size_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
}

void SceneController::cursor_callback(GLFWwindow* window, double xpos, double ypos)
{
    SceneController* controller = static_cast<SceneController*>(glfwGetWindowUserPointer(window));
    if (controller == nullptr || controller->camera == nullptr)
    {
        return;
    }

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
    {
        if (controller->firstMouse)
        {
            controller->lastX = xpos;
            controller->lastY = ypos;
            controller->firstMouse = false;
        }

        float xoffset = static_cast<float>(xpos - controller->lastX);
        float yoffset = static_cast<float>(controller->lastY - ypos);

        controller->lastX = xpos;
        controller->lastY = ypos;

        float sensitivity = 0.005f;
        controller->camera->addAngles(-yoffset * sensitivity, xoffset * sensitivity);
    }
    else
    {
        controller->firstMouse = true;
    }
}

void SceneController::mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    SceneController* controller = static_cast<SceneController*>(glfwGetWindowUserPointer(window));
    if (controller == nullptr)
    {
        return;
    }

    if (action == GLFW_PRESS && (button == GLFW_MOUSE_BUTTON_LEFT || button == GLFW_MOUSE_BUTTON_MIDDLE))
    {
        controller->pendingClick = button;
    }
}

void SceneController::window_size_callback(GLFWwindow* window, int width, int height)
{
    SceneController* controller = static_cast<SceneController*>(glfwGetWindowUserPointer(window));
    if (controller == nullptr)
    {
        return;
    }

    glViewport(0, 0, width, height);
    if (width > 0 && height > 0 && controller->camera != nullptr)
    {
        controller->camera->updateAspectRatio(width, height);
    }
}

void SceneController::handleMouseClick(int button)
{
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);

    int winW, winH, fbW, fbH;
    glfwGetWindowSize(window, &winW, &winH);
    glfwGetFramebufferSize(window, &fbW, &fbH);

    if (winW <= 0 || winH <= 0 || fbW <= 0 || fbH <= 0)
    {
        return;
    }

    GLint x = static_cast<GLint>(xpos * fbW / winW);
    GLint y = static_cast<GLint>(ypos * fbH / winH);
    GLint newy = fbH - y - 1;

    if (x < 0 || x >= fbW || newy < 0 || newy >= fbH)
    {
        return;
    }

    GLbyte color[4] = { 0 };
    GLfloat depth = 1.0f;
    GLuint index = 0;

    glReadPixels(x, newy, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, color);
    glReadPixels(x, newy, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);
    glReadPixels(x, newy, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);

    printf("Clicked on pixel %d, %d, color %02hhx%02hhx%02hhx%02hhx, depth %f, stencil index %u\n", x, y, color[0], color[1], color[2], color[3], depth, index);

    if (currentSceneIndex < 0 || currentSceneIndex >= static_cast<int>(scenes.size()))
    {
        return;
    }
    Scene* activeScene = scenes[currentSceneIndex];

    if (button == GLFW_MOUSE_BUTTON_LEFT && index > 0)
    {
        printf("You deleted object ID: %u\n", index);
        activeScene->removeObject(static_cast<int>(index - 1));
        selectedObjectIndex = -1; 
    }
    else if (button == GLFW_MOUSE_BUTTON_MIDDLE && index > 0)
    {
        selectedObjectIndex = static_cast<int>(index - 1);
        printf("You picked object ID: %u\n", index);
    }
}

void SceneController::handlePlanting()
{
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);

    int winW, winH, fbW, fbH;
    glfwGetWindowSize(window, &winW, &winH);
    glfwGetFramebufferSize(window, &fbW, &fbH);

    if (winW <= 0 || winH <= 0 || fbW <= 0 || fbH <= 0)
    {
        return;
    }

    GLint x = static_cast<GLint>(xpos * fbW / winW);
    GLint y = static_cast<GLint>(ypos * fbH / winH);
    GLint newy = fbH - y - 1;

    if (x < 0 || x >= fbW || newy < 0 || newy >= fbH)
    {
        return;
    }

    GLfloat depth = 1.0f;
    glReadPixels(x, newy, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);

    if (depth < 1.0f)
    {
        glm::vec3 screenX(static_cast<float>(x), static_cast<float>(newy), depth);
        glm::mat4 view = camera->getViewMatrix();
        glm::mat4 projection = camera->getProjectionMatrix();
        glm::vec4 viewPort(0.0f, 0.0f, static_cast<float>(fbW), static_cast<float>(fbH));

        glm::vec3 pos = glm::unProject(screenX, view, projection, viewPort);
        printf("Input F: unProject [%f,%f,%f]\n", pos.x, pos.y, pos.z);

        if (currentSceneIndex >= 0 && currentSceneIndex < static_cast<int>(scenes.size()))
        {
            scenes[currentSceneIndex]->plantObject(pos, selectedObjectIndex);
        }
    }
}

void SceneController::processInput(float deltaTime)
{
    const float cameraSpeed = 3.0f;
    float distance = cameraSpeed * deltaTime;

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }

    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
    {
        if (!f_keyPressed)
        {
            pendingPlant = true;
            f_keyPressed = true;
        }
    }
    else
    {
        f_keyPressed = false; 
    }

    for (int i = 0; i < static_cast<int>(scenes.size()) && i < 9; ++i)
    {
        if (glfwGetKey(window, GLFW_KEY_1 + i) == GLFW_PRESS)
        {
            currentSceneIndex = i;
            selectedObjectIndex = -1;
        }
    }

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) { camera->moveForward(distance); }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) { camera->moveBackward(distance); }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) { camera->moveLeft(distance); }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) { camera->moveRight(distance); }
}

void SceneController::processPendingClick()
{
    if (pendingClick != -1)
    {
        handleMouseClick(pendingClick);
        pendingClick = -1;
    }

    if (pendingPlant)
    {
        handlePlanting();
        pendingPlant = false;
    }
}