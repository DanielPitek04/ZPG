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
#include "Models/plain.h"
#include "Models/clock.h"
#include "Models/clock_pillar.h"

#include <iostream>
#include <cstdlib>
#include <ctime>

Application::Application() : window(nullptr), currentSceneIndex(0) 
{
    camera = new Camera();
}

Application::~Application()
{
    for (auto s : scenes)
    {
        delete s;
    }
    scenes.clear();

    delete camera;

    shaderManager.clear();
    resourceManager.clear();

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
    glEnable(GL_DEPTH_TEST);
}

void Application::createModels()
{
    resourceManager.addModel(new Model(points, sizeof(points), 6));
    float triangleVertices[] = {
         0.0f,  0.5f, 0.0f,  1.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,
         0.5f, -0.5f, 0.0f,  0.0f, 0.0f, 1.0f
    };
    resourceManager.addModel(new Model(triangleVertices, sizeof(triangleVertices), 6)); 
    resourceManager.addModel(new Model(sphere, sizeof(sphere), 6)); 
    resourceManager.addModel(new Model(earth, sizeof(earth), 9));   
    resourceManager.addModel(new Model(sun, sizeof(sun), 9));       
    resourceManager.addModel(new Model(moon, sizeof(moon), 9));    
    resourceManager.addModel(new Model(star, sizeof(star), 6));     
    resourceManager.addModel(new Model(tree, sizeof(tree), 6));     
    resourceManager.addModel(new Model(bushes, sizeof(bushes), 6)); 
    resourceManager.addModel(new Model(gift, sizeof(gift), 6));     
    resourceManager.addModel(new Model(plain, sizeof(plain), 6));   
    resourceManager.addModel(new Model(clockModel, sizeof(clockModel), 9)); 
    resourceManager.addModel(new Model(clockPillar, sizeof(clockPillar), 6));
}

void Application::createScenes()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    createModels();
    Model* mLogin = resourceManager.getModel(0);
    Model* mTriangle = resourceManager.getModel(1);
    Model* mSphere = resourceManager.getModel(2);
    Model* mEarth = resourceManager.getModel(3);
    Model* mSun = resourceManager.getModel(4);
    Model* mMoon = resourceManager.getModel(5);
    Model* mStar = resourceManager.getModel(6);
    Model* mTree = resourceManager.getModel(7);
    Model* mBush = resourceManager.getModel(8);
    Model* mGift = resourceManager.getModel(9);
    Model* mGround = resourceManager.getModel(10);
    Model* mClock = resourceManager.getModel(11);
    Model* mPillar = resourceManager.getModel(12);

    ShaderProgram* spBasic = shaderManager.createProgram("shaders/basic.vert", "shaders/basic.frag");
    ShaderProgram* spBush = shaderManager.createProgram("shaders/bushes.vert", "shaders/bushes.frag");
    ShaderProgram* spGift = shaderManager.createProgram("shaders/gift.vert", "shaders/gift.frag");
    ShaderProgram* spTree = shaderManager.createProgram("shaders/tree.vert", "shaders/tree.frag");
    ShaderProgram* spGround = shaderManager.createProgram("shaders/plain.vert", "shaders/plain.frag");
    ShaderProgram* spClock = shaderManager.createProgram("shaders/clock.vert", "shaders/clock.frag");
    ShaderProgram* spPillar = shaderManager.createProgram("shaders/pillar.vert", "shaders/pillar.frag");

    camera->addObserver(spBasic);
    camera->addObserver(spBush);
    camera->addObserver(spGift);
    camera->addObserver(spTree);
    camera->addObserver(spGround);
    camera->addObserver(spClock);
    camera->addObserver(spPillar);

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

    CompositeTransformation* tGround = new CompositeTransformation();
    tGround->addTransformation(new Translate(0.0f, -0.5f, 0.0f));
    tGround->addTransformation(new Scale(8.0f));
    scene3->addObject(new DrawableObject(mGround, spGround, tGround));

    CompositeTransformation* tMoon1 = new CompositeTransformation();
    tMoon1->addTransformation(new Translate(0.0f, 3.5f, -8.0f));
    tMoon1->addTransformation(new Scale(0.5f));
    scene3->addObject(new DrawableObject(mMoon, spBasic, tMoon1));

    for (int i = 0; i < 150; i++) 
    {
        float x = -15.0f + static_cast<float>(rand()) / RAND_MAX * 30.0f;
        float z = -15.0f + static_cast<float>(rand()) / RAND_MAX * 30.0f;
        float y = 2.0f + static_cast<float>(rand()) / RAND_MAX * 10.0f;

        CompositeTransformation* tStar = new CompositeTransformation();
        tStar->addTransformation(new Translate(x, y, z));
        tStar->addTransformation(new Scale(0.015f)); 
        scene3->addObject(new DrawableObject(mStar, spBasic, tStar));
    }

    for (int i = 0; i < 150; i++)
    {
        float x = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f; 
        float z = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f; 

        float scale = 0.05f + static_cast<float>(rand()) / RAND_MAX * 0.08f;
        float rotAngle = static_cast<float>(rand()) / RAND_MAX * 360.0f;

        CompositeTransformation* tTree = new CompositeTransformation();
        tTree->addTransformation(new Translate(x, -0.5f, z)); 
        tTree->addTransformation(new Rotate(glm::radians(rotAngle), 0.0f, 1.0f, 0.0f)); 
        tTree->addTransformation(new Scale(scale));

        scene3->addObject(new DrawableObject(mTree, spTree, tTree));
    }

    for (int i = 0; i < 80; i++)
    {
        float x = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
        float z = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;

        float scale = 0.08f + static_cast<float>(rand()) / RAND_MAX * 0.12f;
        float rotAngle = static_cast<float>(rand()) / RAND_MAX * 360.0f;

        CompositeTransformation* tBush = new CompositeTransformation();
        tBush->addTransformation(new Translate(x, -0.5f, z));
        tBush->addTransformation(new Rotate(glm::radians(rotAngle), 0.0f, 1.0f, 0.0f));
        tBush->addTransformation(new Scale(scale));

        scene3->addObject(new DrawableObject(mBush, spBush, tBush));
    }

    CompositeTransformation* tGift1 = new CompositeTransformation();
    tGift1->addTransformation(new Translate(-0.5f, -0.5f, -1.0f));
    tGift1->addTransformation(new Scale(0.1f));
    scene3->addObject(new DrawableObject(mGift, spGift, tGift1));

    CompositeTransformation* tGift2 = new CompositeTransformation();
    tGift2->addTransformation(new Translate(0.0f, -0.5f, -1.5f));
    tGift2->addTransformation(new Scale(0.1f));
    scene3->addObject(new DrawableObject(mGift, spGift, tGift2));

    CompositeTransformation* tGift3 = new CompositeTransformation();
    tGift3->addTransformation(new Translate(0.5f, -0.5f, -1.0f));
    tGift3->addTransformation(new Scale(0.1f));
    scene3->addObject(new DrawableObject(mGift, spGift, tGift3));

    CompositeTransformation* tPillar1 = new CompositeTransformation();
    tPillar1->addTransformation(new Translate(6.5f, -0.1f, 0.0f));
    tPillar1->addTransformation(new Rotate(glm::radians(-90.0f), 1.0f, 0.0f, 0.0f));
    tPillar1->addTransformation(new Scale(0.45f, 0.45f, 0.4f));
    scene3->addObject(new DrawableObject(mPillar, spPillar, tPillar1));

    CompositeTransformation* tClock1 = new CompositeTransformation();
    tClock1->addTransformation(new Translate(6.5f, 0.01f, 0.02f));
    tClock1->addTransformation(new Rotate(glm::radians(180.0f), 0.0f, 1.0f, 0.0f));
    tClock1->addTransformation(new Scale(-0.10f, 0.10f, 0.10f));
    scene3->addObject(new DrawableObject(mClock, spClock, tClock1));

    CompositeTransformation* tPillar2 = new CompositeTransformation();
    tPillar2->addTransformation(new Translate(-6.5f, -0.1f, 2.0f));
    tPillar2->addTransformation(new Rotate(glm::radians(-90.0f), 1.0f, 0.0f, 0.0f));
    tPillar2->addTransformation(new Scale(0.45f, 0.45f, 0.4f));
    scene3->addObject(new DrawableObject(mPillar, spPillar, tPillar2));

    CompositeTransformation* tClock2 = new CompositeTransformation();
    tClock2->addTransformation(new Translate(-6.5f, 0.01f, 2.02f));
    tClock2->addTransformation(new Rotate(glm::radians(180.0f), 0.0f, 1.0f, 0.0f));
    tClock2->addTransformation(new Scale(-0.10f, 0.10f, 0.10f));
    scene3->addObject(new DrawableObject(mClock, spClock, tClock2));

    CompositeTransformation* tLogin3 = new CompositeTransformation();
    tLogin3->addTransformation(new Translate(1.5f, 3.5f, -8.0f));
    tLogin3->addTransformation(new Scale(0.3f));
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

    for (int i = 0; i < 130; i++)
    {
        float x = -10.0f + static_cast<float>(rand()) / RAND_MAX * 20.0f;
        float y = -10.0f + static_cast<float>(rand()) / RAND_MAX * 20.0f;
        float z = -10.0f + static_cast<float>(rand()) / RAND_MAX * 20.0f;

        CompositeTransformation* tStar = new CompositeTransformation();
        tStar->addTransformation(new Translate(x, y, z));
        tStar->addTransformation(new Scale(0.02f));
        scene6->addObject(new DrawableObject(mStar, spBasic, tStar));
    }

    CompositeTransformation* tSun = new CompositeTransformation();
    tSun->addTransformation(new DynamicRotate(glm::radians(20.0f), 0.0f, 1.0f, 0.0f));
    tSun->addTransformation(new Scale(0.2f));
    scene6->addObject(new DrawableObject(mSun, spBasic, tSun));

    CompositeTransformation* tEarth = new CompositeTransformation();
    tEarth->addTransformation(new DynamicRotate(glm::radians(20.0f), 0.0f, 1.0f, 0.0f));
    tEarth->addTransformation(new Translate(0.5f, 0.0f, 0.0f));
    tEarth->addTransformation(new DynamicRotate(glm::radians(90.0f), 0.0f, 1.0f, 0.0f));
    tEarth->addTransformation(new Scale(0.08f));
    scene6->addObject(new DrawableObject(mEarth, spBasic, tEarth));

    CompositeTransformation* tMoon2 = new CompositeTransformation();
    tMoon2->addTransformation(new DynamicRotate(glm::radians(20.0f), 0.0f, 1.0f, 0.0f));
    tMoon2->addTransformation(new Translate(0.5f, 0.0f, 0.0f));
    tMoon2->addTransformation(new DynamicRotate(glm::radians(80.0f), 0.0f, 1.0f, 0.0f));
    tMoon2->addTransformation(new Translate(0.15f, 0.0f, 0.0f));
    tMoon2->addTransformation(new Scale(0.04f));
    scene6->addObject(new DrawableObject(mMoon, spBasic, tMoon2));

    scenes.push_back(scene6);
}

void Application::run()
{
    Renderer renderer(window, scenes, currentSceneIndex, camera);
    renderer.run();
}