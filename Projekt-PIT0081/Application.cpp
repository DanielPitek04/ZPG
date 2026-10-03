#include "Application.h"
#include "Models/sphere.h" 
#include "Models/PIT0081.h"
#include "Models/tree.h"  
#include "Models/bushes.h" 
#include "Models/gift.h"
#include <iostream>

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
    for (auto sp : shaderPrograms)
    {
        delete sp;
    }
    for (auto sh : shaders) 
    {
        delete sh;
    }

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

void Application::createScenes()
{
	// Shaders for tree, triangle and login object
    Shader* vsBasic = new Shader(GL_VERTEX_SHADER, "shaders/basic.vert");
    Shader* fsBasic = new Shader(GL_FRAGMENT_SHADER, "shaders/basic.frag");
    shaders.push_back(vsBasic);
    shaders.push_back(fsBasic);
    ShaderProgram* spBasic = new ShaderProgram(vsBasic, fsBasic);
    shaderPrograms.push_back(spBasic);

    // Shaders for sphere
    Shader* vsSphere = new Shader(GL_VERTEX_SHADER, "shaders/sphere.vert");
    Shader* fsSphere = new Shader(GL_FRAGMENT_SHADER, "shaders/sphere.frag");
    shaders.push_back(vsSphere);
    shaders.push_back(fsSphere);
    ShaderProgram* spSphere = new ShaderProgram(vsSphere, fsSphere);
    shaderPrograms.push_back(spSphere);

    // Shaders for bushes
    Shader* vsBush = new Shader(GL_VERTEX_SHADER, "shaders/bushes.vert");
    Shader* fsBush = new Shader(GL_FRAGMENT_SHADER, "shaders/bushes.frag");
    shaders.push_back(vsBush);
    shaders.push_back(fsBush);
    ShaderProgram* spBush = new ShaderProgram(vsBush, fsBush);
    shaderPrograms.push_back(spBush);

    // Shaders for gifts 
    Shader* vsGift = new Shader(GL_VERTEX_SHADER, "shaders/gift.vert");
    Shader* fsGift = new Shader(GL_FRAGMENT_SHADER, "shaders/gift.frag");
    shaders.push_back(vsGift);
    shaders.push_back(fsGift);
    ShaderProgram* spGift = new ShaderProgram(vsGift, fsGift);
    shaderPrograms.push_back(spGift);


    Model* mLogin = new Model(points, sizeof(points));
    models.push_back(mLogin);

	// 1st Scene: Triangle and Login
    Scene* scene1 = new Scene();
    float triangleVertices[] = {
         0.0f,  0.5f, 0.0f,  1.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,
         0.5f, -0.5f, 0.0f,  0.0f, 0.0f, 1.0f
    };
    Model* mTriangle = new Model(triangleVertices, sizeof(triangleVertices));
    models.push_back(mTriangle);
    scene1->addObject(new DrawableObject(mTriangle, spBasic));

    DrawableObject* loginScene1 = new DrawableObject(mLogin, spBasic);
    loginScene1->setScale(0.2f);
    loginScene1->setPosition(0.7f, 0.8f, 0.0f);
    scene1->addObject(loginScene1);
    scenes.push_back(scene1);


	// 2nd Scene: Sphere and Login
    Scene* scene2 = new Scene();
    Model* mSphere = new Model(sphere, sizeof(sphere));
    models.push_back(mSphere);

    DrawableObject* sphereObj = new DrawableObject(mSphere, spBasic);
    sphereObj->setScale(0.5f);
    scene2->addObject(sphereObj);

    DrawableObject* loginScene2 = new DrawableObject(mLogin, spBasic);
    loginScene2->setScale(0.2f);
    loginScene2->setPosition(0.7f, 0.8f, 0.0f);
    scene2->addObject(loginScene2);
    scenes.push_back(scene2);


	// 3rd Scene: Trees and Bushes with Sun
    Scene* scene3 = new Scene();

    Model* mTree = new Model(tree, sizeof(tree));
    models.push_back(mTree);

    Model* mBush = new Model(bushes, sizeof(bushes));
    models.push_back(mBush);

    Model* mGift = new Model(gift, sizeof(gift));
    models.push_back(mGift);

    DrawableObject* sunObj = new DrawableObject(mSphere, spSphere);
    sunObj->setScale(0.15f);
    sunObj->setPosition(0.0f, 0.7f, 0.0f);
    scene3->addObject(sunObj);

    for (int i = 0; i < 7; i++)
    {
        DrawableObject* treeObj = new DrawableObject(mTree, spBasic);
        treeObj->setScale(0.10f);
        treeObj->setPosition(-0.8f + (i * 0.25f), -0.3f, 0.0f);
        scene3->addObject(treeObj);
    }
    for (int i = 0; i < 7; i++)
    {
        DrawableObject* treeObj = new DrawableObject(mTree, spBasic);
        treeObj->setScale(0.08f);
        treeObj->setPosition(-0.7f + (i * 0.25f), -0.7f, 0.0f);
        scene3->addObject(treeObj);
    }

    for (int i = 0; i < 6; i++)
    {
        DrawableObject* bushObj = new DrawableObject(mBush, spBush);
        bushObj->setScale(0.07f);
        bushObj->setPosition(-0.85f + (i * 0.3f), -0.75f, 0.0f);
        scene3->addObject(bushObj);
    }
    for (int i = 0; i < 6; i++)
    {
        DrawableObject* bushObj = new DrawableObject(mBush, spBush);
        bushObj->setScale(0.06f);
        bushObj->setPosition(-0.7f + (i * 0.3f), -0.85f, 0.0f);
        scene3->addObject(bushObj);
    }

    DrawableObject* gift1 = new DrawableObject(mGift, spGift);
    gift1->setScale(0.1f);
    gift1->setPosition(-0.3f, -0.8f, 0.0f);
    scene3->addObject(gift1);

    DrawableObject* gift2 = new DrawableObject(mGift, spGift);
    gift2->setScale(0.1f);
    gift2->setPosition(0.0f, -0.8f, 0.0f);
    scene3->addObject(gift2);

    DrawableObject* gift3 = new DrawableObject(mGift, spGift);
    gift3->setScale(0.1f);
    gift3->setPosition(0.3f, -0.8f, 0.0f);
    scene3->addObject(gift3);

    DrawableObject* loginScene3 = new DrawableObject(mLogin, spBasic);
    loginScene3->setScale(0.2f);
    loginScene3->setPosition(0.7f, 0.8f, 0.0f);
    scene3->addObject(loginScene3);

    scenes.push_back(scene3);

	// 4th Scene: Rotating Login Object
    Scene* scene4 = new Scene();
    loginObj = new DrawableObject(mLogin, spBasic);
    loginObj->setScale(0.5f);
    scene4->addObject(loginObj);
    scenes.push_back(scene4);

	// 5th Scene: Big Gift and Login
    Scene* scene5 = new Scene();
    DrawableObject* bigGift = new DrawableObject(mGift, spGift);
    bigGift->setScale(1.0f); 
    bigGift->setPosition(0.0f, 0.0f, 0.0f);
    scene5->addObject(bigGift);

    DrawableObject* loginScene5 = new DrawableObject(mLogin, spBasic);
    loginScene5->setScale(0.2f);
    loginScene5->setPosition(0.7f, 0.8f, 0.0f); 
    scene5->addObject(loginScene5);
    scenes.push_back(scene5);
}

void Application::run()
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