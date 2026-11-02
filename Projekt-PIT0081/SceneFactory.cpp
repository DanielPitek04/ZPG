#include "SceneFactory.h"
#include "Translate.h"
#include "Rotate.h"
#include "DynamicRotate.h"
#include "Scale.h"
#include "CompositeTransformation.h"
#include "DrawableObject.h"
#include "Material.h"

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
#include "Models/ufo.h"
#include "Models/mars.h"

#include <cstdlib>
#include <ctime>

void SceneFactory::createModels(ResourceManager& rm)
{
    rm.addModel(new Model(points, sizeof(points), 6));
    float triangleVertices[] = {
         0.0f,  0.5f, 0.0f,  1.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,
         0.5f, -0.5f, 0.0f,  0.0f, 0.0f, 1.0f };
    rm.addModel(new Model(triangleVertices, sizeof(triangleVertices), 6));
    rm.addModel(new Model(sphere, sizeof(sphere), 6));
    rm.addModel(new Model(earth, sizeof(earth), 9));
    rm.addModel(new Model(sun, sizeof(sun), 9));
    rm.addModel(new Model(moon, sizeof(moon), 9));
    rm.addModel(new Model(star, sizeof(star), 6));
    rm.addModel(new Model(tree, sizeof(tree), 6));
    rm.addModel(new Model(bushes, sizeof(bushes), 6));
    rm.addModel(new Model(gift, sizeof(gift), 6));
    rm.addModel(new Model(plain, sizeof(plain), 6)); 
    rm.addModel(new Model(clockModel, sizeof(clockModel), 9, true));
    rm.addModel(new Model(clockPillar, sizeof(clockPillar), 6)); 
    rm.addModel(new Model(ufo, sizeof(ufo), 9)); 
    rm.addModel(new Model(mars, sizeof(mars), 9)); 
    float texturedPlainVertices[] = {
         1.0f, 0.0f,  1.0f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
         1.0f, 0.0f, -1.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,
        -1.0f, 0.0f, -1.0f,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f,

        -1.0f, 0.0f,  1.0f,   0.0f, 1.0f, 0.0f,   0.0f, 1.0f,
         1.0f, 0.0f,  1.0f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
        -1.0f, 0.0f, -1.0f,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f
    };
    rm.addModel(new Model(texturedPlainVertices, sizeof(texturedPlainVertices), 8));
}

void SceneFactory::mainSceneLight(Light* light, ShaderProgram* spAmbient, ShaderProgram* spLambert, ShaderProgram* spPhong, ShaderProgram* spBlinn)
{
    light->setPosition(glm::vec3(0.0f, 0.0f, 0.0f));
    light->setColor(glm::vec3(1.0f, 1.0f, 1.0f));
    light->setAttenuation(1.0f, 0.09f, 0.032f);

    light->attach(spAmbient);
    light->attach(spLambert);
    light->attach(spPhong);
    light->attach(spBlinn);
}

void SceneFactory::forestSceneLight(Light* forestLight, ShaderProgram* spTree, ShaderProgram* spClock, ShaderProgram* spForestLambert)
{
    forestLight->setPosition(glm::vec3(0.0f, -0.2f, 0.0f));
    forestLight->setColor(glm::vec3(1.0f, 0.85f, 0.3f));
    forestLight->setAttenuation(1.0f, 1.2f, 2.5f);

    forestLight->attach(spTree);
    forestLight->attach(spClock);
    forestLight->attach(spForestLambert);
}

std::vector<Scene*> SceneFactory::createScenes(ResourceManager& rm, ShaderManager& sm, Camera* camera, Light* light, Light* forestLight)
{
    srand(static_cast<unsigned int>(time(nullptr)));
    std::vector<Scene*> scenes;

    createModels(rm);

    Model* mLogin = rm.getModel(0);
    Model* mTriangle = rm.getModel(1);
    Model* mSphere = rm.getModel(2);
    Model* mEarth = rm.getModel(3);
    Model* mSun = rm.getModel(4);
    Model* mMoon = rm.getModel(5);
    Model* mStar = rm.getModel(6);
    Model* mTree = rm.getModel(7);
    Model* mBush = rm.getModel(8);
    Model* mGift = rm.getModel(9);
    Model* mGround = rm.getModel(10);
    Model* mClock = rm.getModel(11);
    Model* mPillar = rm.getModel(12);
    Model* mUFO = rm.getModel(13);
    Model* mMars = rm.getModel(14);
    Model* mTexturedPlain = rm.getModel(15);

    ShaderProgram* spBasic = sm.createProgram("shaders/basic.vert", "shaders/basic.frag", camera);
    ShaderProgram* spGift = sm.createProgram("shaders/gift.vert", "shaders/gift.frag", camera);
    ShaderProgram* spTree = sm.createProgram("shaders/tree.vert", "shaders/tree.frag", camera);
    ShaderProgram* spClock = sm.createProgram("shaders/clock.vert", "shaders/clock.frag", camera);
    ShaderProgram* spAmbient = sm.createProgram("shaders/shader.vert", "shaders/ambient.frag", camera);
    ShaderProgram* spLambert = sm.createProgram("shaders/shader.vert", "shaders/lambert.frag", camera);
    ShaderProgram* spPhong = sm.createProgram("shaders/shader.vert", "shaders/phong.frag", camera);
    ShaderProgram* spBlinn = sm.createProgram("shaders/shader.vert", "shaders/blinn.frag", camera);
    ShaderProgram* spForestLambert = sm.createProgram("shaders/shader.vert", "shaders/lambert.frag", camera);
    ShaderProgram* spTexture = sm.createProgram("shaders/texture.vert", "shaders/texture.frag", camera);
    ShaderProgram* spUI = sm.createProgram("shaders/basic.vert", "shaders/basic.frag");
    spUI->useProgram();
    spUI->setUniform("viewMatrix", glm::mat4(1.0f));
    spUI->setUniform("projectionMatrix", glm::mat4(1.0f));

    mainSceneLight(light, spAmbient, spLambert, spPhong, spBlinn);

    CompositeTransformation* tLoginHUD = new CompositeTransformation();
    tLoginHUD->addTransformation(new Translate(0.75f, 0.8f, 0.0f));
    tLoginHUD->addTransformation(new Scale(0.15f));

    // 1st Scene: Triangle and Login
    Scene* scene1 = new Scene();

    CompositeTransformation* tTriangle1 = new CompositeTransformation();
    tTriangle1->addTransformation(new Translate(0.2f, 0.0f, 0.0f));
    tTriangle1->addTransformation(new Rotate(glm::radians(90.0f), 0.0f, 0.0f, 1.0f));
    scene1->addObject(new DrawableObject(mTriangle, spBasic, tTriangle1));

    scene1->addObject(new DrawableObject(mLogin, spUI, tLoginHUD));

    scenes.push_back(scene1);

    // 2nd Scene: Sphere and Login
    Scene* scene2 = new Scene();

    CompositeTransformation* tSphere = new CompositeTransformation();
    tSphere->addTransformation(new Scale(0.5f));
    scene2->addObject(new DrawableObject(mSphere, spBasic, tSphere));

    scene2->addObject(new DrawableObject(mLogin, spUI, tLoginHUD));

    scenes.push_back(scene2);

    // 3rd Scene: Trees and Bushes with Sun
    Scene* scene3 = new Scene();

    forestSceneLight(forestLight, spTree, spClock, spForestLambert);

    CompositeTransformation* tFirefly = new CompositeTransformation();
    tFirefly->addTransformation(new Translate(0.0f, -0.2f, 0.0f));
    tFirefly->addTransformation(new Scale(0.02f));
    DrawableObject* fireflyObj = new DrawableObject(mSphere, spAmbient, tFirefly, glm::vec3(1.0f, 1.0f, 0.0f));
    fireflyObj->getMaterial().ambientStrength = 1.0f;
    scene3->addObject(fireflyObj);

    CompositeTransformation* tGround = new CompositeTransformation();
    tGround->addTransformation(new Translate(0.0f, -0.5f, 0.0f));
    tGround->addTransformation(new Scale(8.0f));
    DrawableObject* groundObj = new DrawableObject(mGround, spForestLambert, tGround, glm::vec3(0.1f, 0.4f, 0.1f));    
    groundObj->getMaterial().ambientStrength = 0.02f;
    scene3->addObject(groundObj);

    CompositeTransformation* tMoon1 = new CompositeTransformation();
    tMoon1->addTransformation(new Translate(0.0f, 3.5f, -8.0f));
    tMoon1->addTransformation(new Scale(0.5f));
    DrawableObject* moonObj = new DrawableObject(mMoon, spAmbient, tMoon1, glm::vec3(0.9f, 0.9f, 0.85f));
    moonObj->getMaterial().ambientStrength = 0.5f;
    scene3->addObject(moonObj);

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
        DrawableObject* bushObj = new DrawableObject(mBush, spForestLambert, tBush, glm::vec3(0.05f, 0.3f, 0.05f));
        bushObj->getMaterial().ambientStrength = 0.02f;
        scene3->addObject(bushObj);
    }

    CompositeTransformation* tPillar1 = new CompositeTransformation();
    tPillar1->addTransformation(new Translate(6.5f, -0.1f, 0.0f));
    tPillar1->addTransformation(new Rotate(glm::radians(-90.0f), 1.0f, 0.0f, 0.0f));
    tPillar1->addTransformation(new Scale(0.45f, 0.45f, 0.4f));
    DrawableObject* pillarObj1 = new DrawableObject(mPillar, spForestLambert, tPillar1, glm::vec3(0.3f, 0.3f, 0.3f));
    pillarObj1->getMaterial().ambientStrength = 0.02f; 
    scene3->addObject(pillarObj1);

    CompositeTransformation* tClock1 = new CompositeTransformation();
    tClock1->addTransformation(new Translate(6.5f, 0.01f, 0.02f));
    tClock1->addTransformation(new Rotate(glm::radians(180.0f), 0.0f, 1.0f, 0.0f));
    tClock1->addTransformation(new Scale(-0.10f, 0.10f, 0.10f));
    scene3->addObject(new DrawableObject(mClock, spClock, tClock1));

    CompositeTransformation* tPillar2 = new CompositeTransformation();
    tPillar2->addTransformation(new Translate(-6.5f, -0.1f, 2.0f));
    tPillar2->addTransformation(new Rotate(glm::radians(-90.0f), 1.0f, 0.0f, 0.0f));
    tPillar2->addTransformation(new Scale(0.45f, 0.45f, 0.4f));
    DrawableObject* pillarObj2 = new DrawableObject(mPillar, spForestLambert, tPillar2, glm::vec3(0.3f, 0.3f, 0.3f));
    pillarObj2->getMaterial().ambientStrength = 0.02f;
    scene3->addObject(pillarObj2);

    CompositeTransformation* tClock2 = new CompositeTransformation();
    tClock2->addTransformation(new Translate(-6.5f, 0.01f, 2.02f));
    tClock2->addTransformation(new Rotate(glm::radians(180.0f), 0.0f, 1.0f, 0.0f));
    tClock2->addTransformation(new Scale(-0.10f, 0.10f, 0.10f));
    scene3->addObject(new DrawableObject(mClock, spClock, tClock2));

    scene3->addObject(new DrawableObject(mLogin, spUI, tLoginHUD));

    scenes.push_back(scene3);

    // 4th Scene: Rotating Login Object
    Scene* scene4 = new Scene();

    CompositeTransformation* tRotatingLogin = new CompositeTransformation();
    tRotatingLogin->addTransformation(new Scale(0.5f));
    tRotatingLogin->addTransformation(new DynamicRotate(glm::radians(90.0f), 0.0f, 1.0f, 0.0f));
    scene4->addObject(new DrawableObject(mLogin, spBasic, tRotatingLogin));

    scene4->addObject(new DrawableObject(mLogin, spUI, tLoginHUD));

    scenes.push_back(scene4);

    // 5th Scene: Big Gift and Login
    Scene* scene5 = new Scene();

    CompositeTransformation* tBigGift = new CompositeTransformation();
    tBigGift->addTransformation(new Translate(0.0f, 0.0f, 0.0f));
    tBigGift->addTransformation(new Scale(1.0f));
    scene5->addObject(new DrawableObject(mGift, spGift, tBigGift));

    scene5->addObject(new DrawableObject(mLogin, spUI, tLoginHUD));

    scenes.push_back(scene5);

    // 6th Scene: Solar System
    Scene* scene6 = new Scene();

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
    DrawableObject* sunObj = new DrawableObject(mSun, spAmbient, tSun);
    sunObj->getMaterial().ambientStrength = 1.0f;
    scene6->addObject(sunObj);

    CompositeTransformation* tUFO = new CompositeTransformation();
    tUFO->addTransformation(new DynamicRotate(glm::radians(35.0f), 0.0f, 1.0f, 0.0f));
    tUFO->addTransformation(new Translate(1.2f, 0.7f, 0.0f));
    tUFO->addTransformation(new Scale(0.12f));
    scene6->addObject(new DrawableObject(mUFO, spPhong, tUFO));

    CompositeTransformation* tEarth = new CompositeTransformation();
    tEarth->addTransformation(new DynamicRotate(glm::radians(20.0f), 0.0f, 1.0f, 0.0f));
    tEarth->addTransformation(new Translate(0.5f, 0.0f, 0.0f));
    tEarth->addTransformation(new DynamicRotate(glm::radians(90.0f), 0.0f, 1.0f, 0.0f));
    tEarth->addTransformation(new Scale(0.08f));
    scene6->addObject(new DrawableObject(mEarth, spPhong, tEarth));

    CompositeTransformation* tMoon2 = new CompositeTransformation();
    tMoon2->addTransformation(new DynamicRotate(glm::radians(20.0f), 0.0f, 1.0f, 0.0f));
    tMoon2->addTransformation(new Translate(0.5f, 0.0f, 0.0f));
    tMoon2->addTransformation(new DynamicRotate(glm::radians(80.0f), 0.0f, 1.0f, 0.0f));
    tMoon2->addTransformation(new Translate(0.15f, 0.0f, 0.0f));
    tMoon2->addTransformation(new Scale(0.04f));
    scene6->addObject(new DrawableObject(mMoon, spPhong, tMoon2));

    CompositeTransformation* tMars = new CompositeTransformation();
    tMars->addTransformation(new DynamicRotate(glm::radians(15.0f), 0.0f, 1.0f, 0.0f));
    tMars->addTransformation(new Translate(0.8f, 0.0f, 0.0f));
    tMars->addTransformation(new DynamicRotate(glm::radians(80.0f), 0.0f, 1.0f, 0.0f));
    tMars->addTransformation(new Scale(0.05f));
    scene6->addObject(new DrawableObject(mMars, spPhong, tMars));

    scene6->addObject(new DrawableObject(mLogin, spUI, tLoginHUD));

    scenes.push_back(scene6);

    // 7th scene: 4 Spheres with Different Shaders 
    Scene* scene7 = new Scene();

    CompositeTransformation* tSphere7_1 = new CompositeTransformation();
    tSphere7_1->addTransformation(new Translate(-1.8f, 0.0f, -1.5f));
    tSphere7_1->addTransformation(new Scale(0.35f));
    DrawableObject* sphere7_1 = new DrawableObject(mSphere, spAmbient, tSphere7_1);
    sphere7_1->getMaterial().ambientStrength = 1.0f;
    scene7->addObject(sphere7_1);

    CompositeTransformation* tSphere7_2 = new CompositeTransformation();
    tSphere7_2->addTransformation(new Translate(-0.6f, 0.0f, -1.5f));
    tSphere7_2->addTransformation(new Scale(0.35f));
    scene7->addObject(new DrawableObject(mSphere, spLambert, tSphere7_2));

    CompositeTransformation* tSphere7_3 = new CompositeTransformation();
    tSphere7_3->addTransformation(new Translate(0.6f, 0.0f, -1.5f));
    tSphere7_3->addTransformation(new Scale(0.35f));
    scene7->addObject(new DrawableObject(mSphere, spPhong, tSphere7_3));

    CompositeTransformation* tSphere7_4 = new CompositeTransformation();
    tSphere7_4->addTransformation(new Translate(1.8f, 0.0f, -1.5f));
    tSphere7_4->addTransformation(new Scale(0.35f));
    scene7->addObject(new DrawableObject(mSphere, spBlinn, tSphere7_4));

    scene7->addObject(new DrawableObject(mLogin, spUI, tLoginHUD));

    scenes.push_back(scene7);

    // 8th scene: 4 Spheres in a Square Formation 
    Scene* scene8 = new Scene();

    CompositeTransformation* tSphere8_1 = new CompositeTransformation();
    tSphere8_1->addTransformation(new Scale(0.5f));
    tSphere8_1->addTransformation(new Translate(3.0f, 0.0f, 3.0f));
    scene8->addObject(new DrawableObject(mSphere, spBlinn, tSphere8_1));

    CompositeTransformation* tSphere8_2 = new CompositeTransformation();
    tSphere8_2->addTransformation(new Scale(0.5f));
    tSphere8_2->addTransformation(new Translate(-3.0f, 0.0f, 3.0f));
    scene8->addObject(new DrawableObject(mSphere, spBlinn, tSphere8_2));

    CompositeTransformation* tSphere8_3 = new CompositeTransformation();
    tSphere8_3->addTransformation(new Scale(0.5f));
    tSphere8_3->addTransformation(new Translate(3.0f, 0.0f, -3.0f));
    scene8->addObject(new DrawableObject(mSphere, spBlinn, tSphere8_3));

    CompositeTransformation* tSphere8_4 = new CompositeTransformation();
    tSphere8_4->addTransformation(new Scale(0.5f));
    tSphere8_4->addTransformation(new Translate(-3.0f, 0.0f, -3.0f));
    scene8->addObject(new DrawableObject(mSphere, spBlinn, tSphere8_4));

    scene8->addObject(new DrawableObject(mLogin, spUI, tLoginHUD));

    scenes.push_back(scene8);

    // 9th Scene: Textured Fence Object
    Scene* scene9 = new Scene();

    Texture* fenceTexture = new Texture("Texture/wooden_fence.png");
    CompositeTransformation* tTexturedPlain = new CompositeTransformation();
    tTexturedPlain->addTransformation(new Translate(0.0f, 0.0f, 0.0f));
    tTexturedPlain->addTransformation(new Scale(2.0f));
    DrawableObject* texturedPlainObj = new DrawableObject(mTexturedPlain, spTexture, tTexturedPlain);
    texturedPlainObj->setTexture(fenceTexture);
    scene9->addObject(texturedPlainObj);

    scene9->addObject(new DrawableObject(mLogin, spUI, tLoginHUD));

    scenes.push_back(scene9);

    return scenes;
}