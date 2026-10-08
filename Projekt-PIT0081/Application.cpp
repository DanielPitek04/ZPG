#include "Application.h"
#include "Renderer.h"
#include "Translate.h"
#include "Rotate.h"
#include "DynamicRotate.h"
#include "Scale.h"
#include "CompositeTransformation.h"

#include "Models/sphere.h" 
#include "Models/PIT0081.h"
#include "Models/tree.h"  
#include "Models/bushes.h" 
#include "Models/gift.h"
#include "Models/earth.h"
#include "Models/sun.h"
#include "Models/moon.h"
#include "Models/star.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

Application::Application() : window(nullptr), currentSceneIndex(0) {}

Application::~Application()
{
    for (auto s : scenes) 
    {
        delete s;
    }
    scenes.clear();

    for (auto m : models)
    {
        delete m;
    }
    models.clear();

    glfwDestroyWindow(window);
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
    glEnable(GL_DEPTH_TEST);
}

void Application::createModels()
{
    Model* mLogin = new Model(points, sizeof(points), 6);
    models.push_back(mLogin);

    float triangleVertices[] = {
         0.0f,  0.5f, 0.0f,  1.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,
         0.5f, -0.5f, 0.0f,  0.0f, 0.0f, 1.0f
    };
    Model* mTriangle = new Model(triangleVertices, sizeof(triangleVertices), 6);
    models.push_back(mTriangle);

    Model* mSphere = new Model(sphere, sizeof(sphere), 6);
    models.push_back(mSphere);

    Model* mEarth = new Model(earth, sizeof(earth), 9);
    models.push_back(mEarth);

    Model* mSun = new Model(sun, sizeof(sun), 9);
    models.push_back(mSun);

    Model* mMoon = new Model(moon, sizeof(moon), 9);
    models.push_back(mMoon);

    Model* mStar = new Model(star, sizeof(star), 6);
    models.push_back(mStar);

    Model* mTree = new Model(tree, sizeof(tree), 6);
    models.push_back(mTree);

    Model* mBush = new Model(bushes, sizeof(bushes), 6);
    models.push_back(mBush);

    Model* mGift = new Model(gift, sizeof(gift), 6);
    models.push_back(mGift);
}

void Application::createScenes()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    createModels();
    Model* mLogin = models[0];
    Model* mTriangle = models[1];
    Model* mSphere = models[2];
    Model* mEarth = models[3];
    Model* mSun = models[4];
    Model* mMoon = models[5];
    Model* mStar = models[6];
    Model* mTree = models[7];
    Model* mBush = models[8];
    Model* mGift = models[9];

    ShaderProgram* spBasic = shaderManager.createProgram("shaders/basic.vert", "shaders/basic.frag");
    ShaderProgram* spBush = shaderManager.createProgram("shaders/bushes.vert", "shaders/bushes.frag");
    ShaderProgram* spGift = shaderManager.createProgram("shaders/gift.vert", "shaders/gift.frag");
    ShaderProgram* spTree = shaderManager.createProgram("shaders/tree.vert", "shaders/tree.frag");

    // 1st Scene: Triangle and Login
    Scene* scene1 = new Scene();

    CompositeTransformation* tTriangle1 = new CompositeTransformation();
    tTriangle1->addTransformation(new Translate(0.2f, 0.0f, 0.0f));
    tTriangle1->addTransformation(new Rotate(glm::radians(90.0f), 0.0f, 0.0f, 1.0f));
    scene1->addObject(new DrawableObject(mTriangle, spBasic, tTriangle1));

    CompositeTransformation* tLogin1 = new CompositeTransformation();
    tLogin1->addTransformation(new Translate(0.7f, 0.8f, 0.0f));
    tLogin1->addTransformation(new Scale(0.2f));
    scene1->addObject(new DrawableObject(mLogin, spBasic, tLogin1));

    scenes.push_back(scene1);

    // 2nd Scene: Sphere and Login
    Scene* scene2 = new Scene();

    CompositeTransformation* tSphere = new CompositeTransformation();
    tSphere->addTransformation(new Scale(0.5f));
    scene2->addObject(new DrawableObject(mSphere, spBasic, tSphere));

    CompositeTransformation* tLogin2 = new CompositeTransformation();
    tLogin2->addTransformation(new Translate(0.7f, 0.8f, 0.0f));
    tLogin2->addTransformation(new Scale(0.2f));
    scene2->addObject(new DrawableObject(mLogin, spBasic, tLogin2));

    scenes.push_back(scene2);

    // 3rd Scene: Trees and Bushes with Sun
    Scene* scene3 = new Scene();

    CompositeTransformation* tSun = new CompositeTransformation();
    tSun->addTransformation(new Translate(0.0f, 0.7f, 0.0f));
    tSun->addTransformation(new Scale(0.15f));
    scene3->addObject(new DrawableObject(mSun, spBasic, tSun));

    for (int i = 0; i < 40; i++)
    {
        float x = -0.75f + static_cast<float>(rand()) / RAND_MAX * 1.5f;
        float y = -0.45f + static_cast<float>(rand()) / RAND_MAX * 0.35f;
        float scale = 0.06f + static_cast<float>(rand()) / RAND_MAX * 0.05f;

        CompositeTransformation* tTree = new CompositeTransformation();
        tTree->addTransformation(new Translate(x, y, 0.0f));
        tTree->addTransformation(new Scale(scale));

        scene3->addObject(new DrawableObject(mTree, spTree, tTree));
    }

    for (int i = 0; i < 40; i++)
    {
        float x = -0.9f + static_cast<float>(rand()) / RAND_MAX * 1.8f;
        float y = -0.75f + static_cast<float>(rand()) / RAND_MAX * 0.2f;
        float scale = 0.04f + static_cast<float>(rand()) / RAND_MAX * 0.04f;

        CompositeTransformation* tBush = new CompositeTransformation();
        tBush->addTransformation(new Translate(x, y, 0.0f));
        tBush->addTransformation(new Scale(scale));

        scene3->addObject(new DrawableObject(mBush, spBush, tBush));
    }

    CompositeTransformation* tGift1 = new CompositeTransformation();
    tGift1->addTransformation(new Translate(-0.3f, -0.8f, 0.0f));
    tGift1->addTransformation(new Scale(0.1f));
    scene3->addObject(new DrawableObject(mGift, spGift, tGift1));

    CompositeTransformation* tGift2 = new CompositeTransformation();
    tGift2->addTransformation(new Translate(0.0f, -0.8f, 0.0f));
    tGift2->addTransformation(new Scale(0.1f));
    scene3->addObject(new DrawableObject(mGift, spGift, tGift2));

    CompositeTransformation* tGift3 = new CompositeTransformation();
    tGift3->addTransformation(new Translate(0.3f, -0.8f, 0.0f));
    tGift3->addTransformation(new Scale(0.1f));
    scene3->addObject(new DrawableObject(mGift, spGift, tGift3));

    CompositeTransformation* tLogin3 = new CompositeTransformation();
    tLogin3->addTransformation(new Translate(0.7f, 0.8f, 0.0f));
    tLogin3->addTransformation(new Scale(0.2f));
    scene3->addObject(new DrawableObject(mLogin, spBasic, tLogin3));

    scenes.push_back(scene3);

    // 4th Scene: Rotating Login Object
    Scene* scene4 = new Scene();

    CompositeTransformation* tRotatingLogin = new CompositeTransformation();
    tRotatingLogin->addTransformation(new Scale(0.5f));
    tRotatingLogin->addTransformation(new DynamicRotate(glm::radians(90.0f), 0.0f, 1.0f, 0.0f));
    scene4->addObject(new DrawableObject(mLogin, spBasic, tRotatingLogin));

    scenes.push_back(scene4);

    // 5th Scene: Big Gift and Login
    Scene* scene5 = new Scene();

    CompositeTransformation* tBigGift = new CompositeTransformation();
    tBigGift->addTransformation(new Translate(0.0f, 0.0f, 0.0f));
    tBigGift->addTransformation(new Scale(1.0f));
    scene5->addObject(new DrawableObject(mGift, spGift, tBigGift));

    CompositeTransformation* tLogin5 = new CompositeTransformation();
    tLogin5->addTransformation(new Translate(0.7f, 0.8f, 0.0f));
    tLogin5->addTransformation(new Scale(0.2f));
    scene5->addObject(new DrawableObject(mLogin, spBasic, tLogin5));

    scenes.push_back(scene5);

    // 6th Scene: Solar System
    Scene* scene6 = new Scene();

    CompositeTransformation* tLogin6 = new CompositeTransformation();
    tLogin6->addTransformation(new Translate(0.7f, 0.8f, 0.0f));
    tLogin6->addTransformation(new Scale(0.2f));
    scene6->addObject(new DrawableObject(mLogin, spBasic, tLogin6));

    for (int i = 0; i < 30; i++)
    {
        float x = -0.95f + static_cast<float>(rand()) / RAND_MAX * 1.9f;
        float y = -0.85f + static_cast<float>(rand()) / RAND_MAX * 1.7f;

        CompositeTransformation* tStar = new CompositeTransformation();
        tStar->addTransformation(new Translate(x, y, 0.5f));
        tStar->addTransformation(new Scale(0.01f));
        scene6->addObject(new DrawableObject(mStar, spBasic, tStar));
    }

    CompositeTransformation* tSunSystem = new CompositeTransformation();
    tSunSystem->addTransformation(new DynamicRotate(glm::radians(20.0f), 0.0f, 1.0f, 0.0f));
    tSunSystem->addTransformation(new Scale(0.2f));
    scene6->addObject(new DrawableObject(mSun, spBasic, tSunSystem));

    CompositeTransformation* tEarth = new CompositeTransformation();
    tEarth->addTransformation(new DynamicRotate(glm::radians(20.0f), 0.0f, 0.0f, 1.0f));
    tEarth->addTransformation(new Translate(0.5f, 0.0f, 0.0f));
    tEarth->addTransformation(new DynamicRotate(glm::radians(90.0f), 0.0f, 1.0f, 0.0f));
    tEarth->addTransformation(new Scale(0.08f));
    scene6->addObject(new DrawableObject(mEarth, spBasic, tEarth));

    CompositeTransformation* tMoon = new CompositeTransformation();
    tMoon->addTransformation(new DynamicRotate(glm::radians(20.0f), 0.0f, 0.0f, 1.0f));
    tMoon->addTransformation(new Translate(0.5f, 0.0f, 0.0f));
    tMoon->addTransformation(new DynamicRotate(glm::radians(80.0f), 0.0f, 0.0f, 1.0f));
    tMoon->addTransformation(new Translate(0.15f, 0.0f, 0.0f));
    tMoon->addTransformation(new Scale(0.04f));
    scene6->addObject(new DrawableObject(mMoon, spBasic, tMoon));

    scenes.push_back(scene6);
}

void Application::run()
{
    Renderer renderer(window, scenes, currentSceneIndex);
    renderer.run();
}