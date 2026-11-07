#include "Application.h"
#include "SceneFactory.h"
#include "Renderer.h"
#include "CompositeTransformation.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

Application::Application() : window(nullptr)
{
    camera = new Camera();
    light = new Light();
    forestLight = new Light();
	classroomLight = new Light();
}

Application::~Application()
{
    for (auto s : scenes)
    {
        delete s;
    }
    scenes.clear();

    shaderManager.clear();
    resourceManager.clear();

    delete camera;
    delete light;
    delete classroomLight;
    delete forestLight;

    if (window)
    {
        glfwDestroyWindow(window);
    }
    glfwTerminate();
}

void printVersionInfo()
{
    printf("OpenGL Version: %s\n", glGetString(GL_VERSION));
    printf("Vendor %s\n", glGetString(GL_VENDOR));
    printf("Renderer %s\n", glGetString(GL_RENDERER));
    printf("GLSL %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
    int major, minor, revision;
    glfwGetVersion(&major, &minor, &revision);
    printf("Using GLFW %i.%i.%i\n", major, minor, revision);
}

void Application::initialization()
{
    if (!glfwInit())
    {
        exit(EXIT_FAILURE);
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4);

    window = glfwCreateWindow(800, 600, "ZPG", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
    {
        printf("GLAD initialization failed\n");
        exit(-1);
    }

    printVersionInfo();

    glfwSetWindowUserPointer(window, this);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

    glEnable(GL_MULTISAMPLE);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
}

void Application::createScenes()
{
    scenes = SceneFactory::createScenes(resourceManager, shaderManager, camera, light, forestLight, classroomLight);
}

void Application::run()
{
    Renderer renderer(window, scenes, camera, forestLight);
    renderer.run();
}