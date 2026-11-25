#include "SceneController.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cstdio>

SceneController::SceneController(GLFWwindow* window, Camera* camera, std::vector<Scene*>& scenes, int& currentSceneIndex)
    : window(window), camera(camera), scenes(scenes), currentSceneIndex(currentSceneIndex),
    pointA(0.0f), hasPointA(false), i_keyPressed(false) {}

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
    if (controller == nullptr || controller->camera == nullptr) { return; }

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

void SceneController::window_size_callback(GLFWwindow* window, int width, int height)
{
    SceneController* controller = static_cast<SceneController*>(glfwGetWindowUserPointer(window));
    if (controller == nullptr) { return; }

    glViewport(0, 0, width, height);
    if (width > 0 && height > 0 && controller->camera != nullptr)
    {
        controller->camera->updateAspectRatio(width, height);
    }
}

void SceneController::mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    SceneController* controller = static_cast<SceneController*>(glfwGetWindowUserPointer(window));
    if (controller == nullptr) { return; }

    if (action == GLFW_PRESS && button == GLFW_MOUSE_BUTTON_LEFT)
    {
        controller->pendingClick = button;
    }
    else if (action == GLFW_PRESS && button == GLFW_MOUSE_BUTTON_MIDDLE)
    {
        controller->clearSelection();
    }
}

void SceneController::handleMouseClick(int button)
{
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);

    int winW, winH, fbW, fbH;
    glfwGetWindowSize(window, &winW, &winH);
    glfwGetFramebufferSize(window, &fbW, &fbH);

    if (winW <= 0 || winH <= 0 || fbW <= 0 || fbH <= 0) { return; }

    GLint x = static_cast<GLint>(xpos * fbW / winW);
    GLint y = static_cast<GLint>(ypos * fbH / winH);
    GLint newy = fbH - y - 1;

    if (x < 0 || x >= fbW || newy < 0 || newy >= fbH) { return; }

    GLuint index = 0;
    glReadPixels(x, newy, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);

    if (currentSceneIndex < 0 || currentSceneIndex >= static_cast<int>(scenes.size())) { return; }

    Scene* activeScene = scenes[currentSceneIndex];

    if (selectedObjectId > 0)
    {
        int oldIndex = activeScene->findIndexByID(selectedObjectId);
        if (oldIndex >= 0)
        {
            activeScene->getObjects()[oldIndex]->setHighlighted(false);
        }
    }

    int objectIndex = activeScene->findIndexByID(static_cast<int>(index));

    if (objectIndex >= 0)
    {
        selectedObjectId = static_cast<int>(index);
        activeScene->getObjects()[objectIndex]->setHighlighted(true);
        printf("[PICKING] Picked object ID: %u (red highlighted)\n", index);
    }
    else
    {
        selectedObjectId = -1;
        printf("[PICKING] Clicked on empty space (Stencil = 0)\n");
    }
}

void SceneController::clearSelection()
{
    if (currentSceneIndex >= 0 && currentSceneIndex < static_cast<int>(scenes.size()))
    {
        Scene* activeScene = scenes[currentSceneIndex];

        if (selectedObjectId > 0)
        {
            int oldIndex = activeScene->findIndexByID(selectedObjectId);
            if (oldIndex >= 0)
            {
                activeScene->getObjects()[oldIndex]->setHighlighted(false);
            }
        }
    }

    selectedObjectId = -1;
    printf("[PICKING] Selection cleared (No object selected)\n");
}

// Keyboard P - Plant selected object
void SceneController::handlePlanting()
{
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);

    int winW, winH, fbW, fbH;
    glfwGetWindowSize(window, &winW, &winH);
    glfwGetFramebufferSize(window, &fbW, &fbH);

    if (winW <= 0 || winH <= 0 || fbW <= 0 || fbH <= 0) { return; }

    GLint x = static_cast<GLint>(xpos * fbW / winW);
    GLint y = static_cast<GLint>(ypos * fbH / winH);
    GLint newy = fbH - y - 1;

    GLfloat depth = 1.0f;
    glReadPixels(x, newy, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);

    if (depth < 1.0f)
    {
        glm::vec3 screenX(static_cast<float>(x), static_cast<float>(newy), depth);
        glm::mat4 view = camera->getViewMatrix();
        glm::mat4 projection = camera->getProjectionMatrix();
        glm::vec4 viewPort(0.0f, 0.0f, static_cast<float>(fbW), static_cast<float>(fbH));

        glm::vec3 pos = glm::unProject(screenX, view, projection, viewPort);

        if (currentSceneIndex >= 0 && currentSceneIndex < static_cast<int>(scenes.size()))
        {
            glm::vec3 cameraPos = camera->getPosition();
            scenes[currentSceneIndex]->plantObject(pos, selectedObjectId, cameraPos);
        }
    }
}

// Keyboard I - Set Path Points A/B for moving object
void SceneController::handleSetPathPoint()
{
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);

    int winW, winH, fbW, fbH;
    glfwGetWindowSize(window, &winW, &winH);
    glfwGetFramebufferSize(window, &fbW, &fbH);

    if (winW <= 0 || winH <= 0 || fbW <= 0 || fbH <= 0) { return; }

    GLint x = static_cast<GLint>(xpos * fbW / winW);
    GLint y = static_cast<GLint>(ypos * fbH / winH);
    GLint newy = fbH - y - 1;

    GLfloat depth = 1.0f;
    glReadPixels(x, newy, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);

    if (depth < 1.0f)
    {
        glm::vec3 screenX(static_cast<float>(x), static_cast<float>(newy), depth);
        glm::mat4 view = camera->getViewMatrix();
        glm::mat4 projection = camera->getProjectionMatrix();
        glm::vec4 viewPort(0.0f, 0.0f, static_cast<float>(fbW), static_cast<float>(fbH));

        glm::vec3 pos = glm::unProject(screenX, view, projection, viewPort);

        if (!hasPointA)
        {
            pointA = pos;
            hasPointA = true;
            printf("[PATH] Point A saved: [%.2f, %.2f, %.2f]. Aim elsewhere and press I for Point B.\n", pos.x, pos.y, pos.z);
        }
        else
        {
            glm::vec3 pointB = pos;
            hasPointA = false;
            printf("[PATH] Point B saved: [%.2f, %.2f, %.2f]. Spawning moving object between A and B...\n", pos.x, pos.y, pos.z);

            if (currentSceneIndex >= 0 && currentSceneIndex < static_cast<int>(scenes.size()))
            {
                scenes[currentSceneIndex]->plantMovingObject(pointA, pointB, selectedObjectId);
            }
        }
    }
    else
    {
        printf("[PATH] Clicked into the sky, point not saved.\n");
    }
}

// Keyboard B - Move selected Bezier control point
void SceneController::handleMoveBezierPoint()
{
    if (selectedObjectId <= 0)
    {
        printf("[BEZIER] Click on a control point sphere first!\n");
        return;
    }

    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);

    int winW, winH, fbW, fbH;
    glfwGetWindowSize(window, &winW, &winH);
    glfwGetFramebufferSize(window, &fbW, &fbH);

    if (winW <= 0 || winH <= 0 || fbW <= 0 || fbH <= 0) { return; }

    GLint x = static_cast<GLint>(xpos * fbW / winW);
    GLint y = static_cast<GLint>(ypos * fbH / winH);
    GLint newy = fbH - y - 1;

    GLfloat depth = 1.0f;
    glReadPixels(x, newy, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);

    if (depth < 1.0f)
    {
        glm::vec3 screenX(static_cast<float>(x), static_cast<float>(newy), depth);
        glm::mat4 view = camera->getViewMatrix();
        glm::mat4 projection = camera->getProjectionMatrix();
        glm::vec4 viewPort(0.0f, 0.0f, static_cast<float>(fbW), static_cast<float>(fbH));

        glm::vec3 pos = glm::unProject(screenX, view, projection, viewPort);

        if (currentSceneIndex >= 0 && currentSceneIndex < static_cast<int>(scenes.size()))
        {
            scenes[currentSceneIndex]->moveBezierPoint(selectedObjectId, pos);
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

    // Keyboard P - Copy paste objects
    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS)
    {
        if (!p_keyPressed)
        {
            pendingPlant = true;
            p_keyPressed = true;
        }
    }
    else
    {
        p_keyPressed = false;
    }

    // Keyboard O - Delete selected object
    if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS)
    {
        if (!o_keyPressed)
        {
            o_keyPressed = true;
            if (selectedObjectId > 0 && currentSceneIndex >= 0 && currentSceneIndex < static_cast<int>(scenes.size()))
            {
                printf("[DELETE] Deleted object ID: %d\n", selectedObjectId);
                scenes[currentSceneIndex]->removeObjectByID(selectedObjectId);
                selectedObjectId = -1;
            }
        }
    }
    else
    {
        o_keyPressed = false;
    }

    // Keyboard I - Parametric move 
    if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS)
    {
        if (!i_keyPressed)
        {
            handleSetPathPoint();
            i_keyPressed = true;
        }
    }
    else
    {
        i_keyPressed = false;
    }

    // Keyboard B - Move selected Bezier control point
    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS)
    {
        if (!b_keyPressed)
        {
            pendingMoveBezier = true;
            b_keyPressed = true;
        }
    }
    else
    {
        b_keyPressed = false;
    }

    // Keyboard F - Toggle Flashlight (SPOTLIGHT)
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
    {
        if (!f_keyPressed)
        {
            f_keyPressed = true;
            if (currentSceneIndex >= 0 && currentSceneIndex < static_cast<int>(scenes.size()))
            {
                for (Light* l : scenes[currentSceneIndex]->getLights())
                {
                    if (l->getType() == LightType::SPOTLIGHT)
                    {
                        l->toggle();
                    }
                }
            }
        }
    }
    else
    {
        f_keyPressed = false;
    }

    // Keyboard G / H / J - Flashlight edge mode
    if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS)
    {
        if (!g_keyPressed)
        {
            g_keyPressed = true;
            if (currentSceneIndex >= 0 && currentSceneIndex < static_cast<int>(scenes.size()))
            {
                for (Light* l : scenes[currentSceneIndex]->getLights())
                {
                    if (l->getType() == LightType::SPOTLIGHT && l->isEnabled())
                    {
                        l->setSpotAngles(12.5f, 12.6f);
                    }
                }
            }
        }
    }
    else
    {
        g_keyPressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS)
    {
        if (!h_keyPressed)
        {
            h_keyPressed = true;
            if (currentSceneIndex >= 0 && currentSceneIndex < static_cast<int>(scenes.size()))
            {
                for (Light* l : scenes[currentSceneIndex]->getLights())
                {
                    if (l->getType() == LightType::SPOTLIGHT && l->isEnabled())
                    {
                        l->setSpotAngles(12.5f, 14.8f);
                    }
                }
            }
        }
    }
    else
    {
        h_keyPressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS)
    {
        if (!j_keyPressed)
        {
            j_keyPressed = true;
            if (currentSceneIndex >= 0 && currentSceneIndex < static_cast<int>(scenes.size()))
            {
                for (Light* l : scenes[currentSceneIndex]->getLights())
                {
                    if (l->getType() == LightType::SPOTLIGHT && l->isEnabled())
                    {
                        l->setSpotAngles(12.5f, 17.5f);
                    }
                }
            }
        }
    }
    else
    {
        j_keyPressed = false;
    }

    for (int i = 0; i < static_cast<int>(scenes.size()) && i < 9; ++i)
    {
        if (glfwGetKey(window, GLFW_KEY_1 + i) == GLFW_PRESS)
        {
            currentSceneIndex = i;
            selectedObjectId = -1;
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

    if (pendingMoveBezier)
    {
        handleMoveBezierPoint();
        pendingMoveBezier = false;
    }
}