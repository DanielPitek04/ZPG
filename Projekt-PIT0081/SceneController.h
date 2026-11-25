#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <glm/glm.hpp>
#include "Camera.h"
#include "Scene.h"

class SceneController
{
private:
    GLFWwindow* window;
    Camera* camera;
    std::vector<Scene*>& scenes;
    int& currentSceneIndex;

    double lastX = 400.0;
    double lastY = 300.0;
    bool firstMouse = true;

    int pendingClick = -1;
    bool pendingPlant = false;
    bool pendingMoveBezier = false;
    int selectedObjectId = -1;

    // Interactive inputs
    bool p_keyPressed = false;
    bool i_keyPressed = false;
    bool o_keyPressed = false;
    bool b_keyPressed = false;

    // Reflector inputs
    bool f_keyPressed = false;
    bool g_keyPressed = false;
    bool h_keyPressed = false;
    bool j_keyPressed = false;

    glm::vec3 pointA;
    bool hasPointA;

    static void cursor_callback(GLFWwindow* window, double xpos, double ypos);
    static void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
    static void window_size_callback(GLFWwindow* window, int width, int height);

    void handleMouseClick(int button);
    void clearSelection();
    void handlePlanting();
    void handleSetPathPoint();
    void handleMoveBezierPoint();

public:
    SceneController(GLFWwindow* window, Camera* camera, std::vector<Scene*>& scenes, int& currentSceneIndex);

    void initialize();
    void processInput(float deltaTime);
    void processPendingClick();
};