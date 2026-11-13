#include "SceneFactory.h"
#include "ModelFactory.h"
#include "TextureFactory.h"
#include "ShaderFactory.h"
#include "LightFactory.h"

#include "Translate.h"
#include "Rotate.h"
#include "DynamicRotate.h"
#include "DynamicTranslate.h"
#include "Scale.h"
#include "CompositeTransformation.h"
#include "DrawableObject.h"
#include "Material.h"
#include "Texture.h"

#include <cstdlib>
#include <ctime>

std::vector<Scene*> SceneFactory::createScenes(ResourceManager& rm, ShaderManager& sm, Camera* camera, Light* light, Light* forestLight, Light* classroomLight)
{
    srand(static_cast<unsigned int>(time(nullptr)));
    std::vector<Scene*> scenes;

    // Loading models for the scenes
    ModelFactory::createModels(rm);

    Model* mLogin = rm.getModel(0);
    Model* mTriangle = rm.getModel(1);
    Model* mSphere = rm.getModel(2);
    Model* mEarth = rm.getModel(3);
    Model* mSun = rm.getModel(4);
    Model* mMoon = rm.getModel(5);
    Model* mStar = rm.getModel(6);
    Model* mTree = rm.getModel(7);
    Model* mBush = rm.getModel(8);
    Model* mGround = rm.getModel(9);
    Model* mClock = rm.getModel(10);
    Model* mPillar = rm.getModel(11);
    Model* mUFO = rm.getModel(12);
    Model* mMars = rm.getModel(13);
    Model* mTexturedPlain = rm.getModel(14);
    Model* mShrek = rm.getModel(15);
    Model* mFiona = rm.getModel(16);
    Model* mToiled = rm.getModel(17);
    Model* mSkybox = rm.getModel(18);
    Model* mEB408 = rm.getModel(19);
    Model* mDoor = rm.getModel(20);
    Model* mWhiteboard = rm.getModel(21);
    Model* mChandelier = rm.getModel(22);
    Model* mSchoolTable = rm.getModel(23);
    Model* mTeren = rm.getModel(24);

	// Loading textures for the scenes
    std::vector<Texture*> sceneTextures = TextureFactory::createTextures(rm);

    // Loading ShaderPrograms for the scenes
    ShaderFactory shaderFactory;
    shaderFactory.createShaders(sm, camera);

    LightFactory::createMainLight(light, shaderFactory.getAmbient(), shaderFactory.getLambert(), shaderFactory.getPhong(), shaderFactory.getBlinn());
    LightFactory::createForestLight(forestLight, shaderFactory.getForestLTree(), shaderFactory.getClock(), shaderFactory.getForestLambert());
    LightFactory::createClassroomLight(classroomLight, shaderFactory.getTexAmbient(), shaderFactory.getTexLambert(), shaderFactory.getTexPhong(), shaderFactory.getTexBlinn());

	// Common transformation for the login object in all scenes
    CompositeTransformation* tLoginHUD = new CompositeTransformation();
    tLoginHUD->addTransformation(new Translate(0.75f, 0.8f, 0.0f));
    tLoginHUD->addTransformation(new Scale(0.15f));

    // 1st Scene: Triangle and Login
    Scene* scene1 = new Scene();

    CompositeTransformation* tTriangle1 = new CompositeTransformation();
    tTriangle1->addTransformation(new Translate(0.2f, 0.0f, 0.0f));
    tTriangle1->addTransformation(new Rotate(glm::radians(90.0f), 0.0f, 0.0f, 1.0f));
    scene1->addObject(new DrawableObject(mTriangle, shaderFactory.getBasic(), tTriangle1));

    scene1->addObject(new DrawableObject(mLogin, shaderFactory.getUI(), tLoginHUD));

    scenes.push_back(scene1);

    // 2nd Scene: Sphere and Login
    Scene* scene2 = new Scene();

    CompositeTransformation* tSphere = new CompositeTransformation();
    tSphere->addTransformation(new Scale(0.5f));
    scene2->addObject(new DrawableObject(mSphere, shaderFactory.getBasic(), tSphere));

    scene2->addObject(new DrawableObject(mLogin, shaderFactory.getUI(), tLoginHUD));

    scenes.push_back(scene2);

    // 3rd Scene: Rotating Login Object
    Scene* scene3 = new Scene();

    CompositeTransformation* tRotatingLogin = new CompositeTransformation();
    tRotatingLogin->addTransformation(new Scale(0.5f));
    tRotatingLogin->addTransformation(new DynamicRotate(glm::radians(90.0f), 0.0f, 1.0f, 0.0f));
    scene3->addObject(new DrawableObject(mLogin, shaderFactory.getBasic(), tRotatingLogin));

    scene3->addObject(new DrawableObject(mLogin, shaderFactory.getUI(), tLoginHUD));

    scenes.push_back(scene3);

    // 4th Scene: Night forest scene with firefly, moon, stars, and login object
    Scene* scene4 = new Scene();

    CompositeTransformation* tFireflyNight = new CompositeTransformation();
    tFireflyNight->addTransformation(new DynamicTranslate(2.0f, 0.5f, 1.5f, 0.3f));
    tFireflyNight->addTransformation(new Scale(0.02f));
    DrawableObject* fireflyNightObj = new DrawableObject(mSphere, shaderFactory.getAmbient(), tFireflyNight, glm::vec3(1.0f, 1.0f, 0.0f));
    fireflyNightObj->getMaterial().ambientStrength = 1.0f;
    scene4->addObject(fireflyNightObj);

    CompositeTransformation* tMoonNight = new CompositeTransformation();
    tMoonNight->addTransformation(new Translate(0.0f, 3.5f, -8.0f));
    tMoonNight->addTransformation(new Scale(0.5f));
    DrawableObject* moonNightObj = new DrawableObject(mMoon, shaderFactory.getAmbient(), tMoonNight, glm::vec3(0.9f, 0.9f, 0.85f));
    moonNightObj->getMaterial().ambientStrength = 0.5f;
    scene4->addObject(moonNightObj);

    for (int i = 0; i < 100; i++)
    {
        float x = -15.0f + static_cast<float>(rand()) / RAND_MAX * 30.0f;
        float z = -15.0f + static_cast<float>(rand()) / RAND_MAX * 30.0f;
        float y = 2.0f + static_cast<float>(rand()) / RAND_MAX * 10.0f;

        CompositeTransformation* tStarNight = new CompositeTransformation();
        tStarNight->addTransformation(new Translate(x, y, z));
        tStarNight->addTransformation(new Scale(0.015f));
        scene4->addObject(new DrawableObject(mStar, shaderFactory.getBasic(), tStarNight));
    }

    CompositeTransformation* tGroundNight = new CompositeTransformation();
    tGroundNight->addTransformation(new Translate(0.0f, -0.5f, 0.0f));
    tGroundNight->addTransformation(new Scale(8.0f));
    DrawableObject* groundNightObj = new DrawableObject(mGround, shaderFactory.getForestLambert(), tGroundNight, glm::vec3(0.1f, 0.5f, 0.1f));
    groundNightObj->getMaterial().ambientStrength = 0.02f;
    scene4->addObject(groundNightObj);

    for (int i = 0; i < 90; i++)
    {
        float x = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
        float z = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
        float scale = 0.05f + static_cast<float>(rand()) / RAND_MAX * 0.08f;
        float rotAngle = static_cast<float>(rand()) / RAND_MAX * 360.0f;

        CompositeTransformation* tTreeNight = new CompositeTransformation();
        tTreeNight->addTransformation(new Translate(x, -0.5f, z));
        tTreeNight->addTransformation(new Rotate(glm::radians(rotAngle), 0.0f, 1.0f, 0.0f));
        tTreeNight->addTransformation(new Scale(scale));
        scene4->addObject(new DrawableObject(mTree, shaderFactory.getForestLTree(), tTreeNight));
    }

    for (int i = 0; i < 50; i++)
    {
        float x = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
        float z = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
        float scale = 0.08f + static_cast<float>(rand()) / RAND_MAX * 0.12f;
        float rotAngle = static_cast<float>(rand()) / RAND_MAX * 360.0f;

        CompositeTransformation* tBushNight = new CompositeTransformation();
        tBushNight->addTransformation(new Translate(x, -0.5f, z));
        tBushNight->addTransformation(new Rotate(glm::radians(rotAngle), 0.0f, 1.0f, 0.0f));
        tBushNight->addTransformation(new Scale(scale));
        DrawableObject* bushNightObj = new DrawableObject(mBush, shaderFactory.getForestLambert(), tBushNight, glm::vec3(0.05f, 0.35f, 0.05f));
        bushNightObj->getMaterial().ambientStrength = 0.02f;
        scene4->addObject(bushNightObj);
    }

    CompositeTransformation* tPillarNight1 = new CompositeTransformation();
    tPillarNight1->addTransformation(new Translate(6.5f, -0.1f, 0.0f));
    tPillarNight1->addTransformation(new Rotate(glm::radians(-90.0f), 1.0f, 0.0f, 0.0f));
    tPillarNight1->addTransformation(new Scale(0.45f, 0.45f, 0.4f));
    DrawableObject* pillarNightObj1 = new DrawableObject(mPillar, shaderFactory.getForestLambert(), tPillarNight1, glm::vec3(0.4f, 0.4f, 0.4f));
    pillarNightObj1->getMaterial().ambientStrength = 0.02f;
    scene4->addObject(pillarNightObj1);

    CompositeTransformation* tClockNight1 = new CompositeTransformation();
    tClockNight1->addTransformation(new Translate(6.5f, 0.01f, 0.02f));
    tClockNight1->addTransformation(new Rotate(glm::radians(180.0f), 0.0f, 1.0f, 0.0f));
    tClockNight1->addTransformation(new Scale(-0.10f, 0.10f, 0.10f));
    scene4->addObject(new DrawableObject(mClock, shaderFactory.getClock(), tClockNight1));

    CompositeTransformation* tPillarNight2 = new CompositeTransformation();
    tPillarNight2->addTransformation(new Translate(-6.5f, -0.1f, 2.0f));
    tPillarNight2->addTransformation(new Rotate(glm::radians(-90.0f), 1.0f, 0.0f, 0.0f));
    tPillarNight2->addTransformation(new Scale(0.45f, 0.45f, 0.4f));
    DrawableObject* pillarNightObj2 = new DrawableObject(mPillar, shaderFactory.getForestLambert(), tPillarNight2, glm::vec3(0.4f, 0.4f, 0.4f));
    pillarNightObj2->getMaterial().ambientStrength = 0.02f;
    scene4->addObject(pillarNightObj2);

    CompositeTransformation* tClockNight2 = new CompositeTransformation();
    tClockNight2->addTransformation(new Translate(-6.5f, 0.01f, 2.02f));
    tClockNight2->addTransformation(new Rotate(glm::radians(180.0f), 0.0f, 1.0f, 0.0f));
    tClockNight2->addTransformation(new Scale(-0.10f, 0.10f, 0.10f));
    scene4->addObject(new DrawableObject(mClock, shaderFactory.getClock(), tClockNight2));

    scene4->addObject(new DrawableObject(mLogin, shaderFactory.getUI(), tLoginHUD));

    scenes.push_back(scene4);

    // 5th Scene: Solar System
    Scene* scene5 = new Scene();

    for (int i = 0; i < 130; i++)
    {
        float x = -10.0f + static_cast<float>(rand()) / RAND_MAX * 20.0f;
        float y = -10.0f + static_cast<float>(rand()) / RAND_MAX * 20.0f;
        float z = -10.0f + static_cast<float>(rand()) / RAND_MAX * 20.0f;

        CompositeTransformation* tStar = new CompositeTransformation();
        tStar->addTransformation(new Translate(x, y, z));
        tStar->addTransformation(new Scale(0.02f));
        scene5->addObject(new DrawableObject(mStar, shaderFactory.getBasic(), tStar));
    }

    CompositeTransformation* tSun = new CompositeTransformation();
    tSun->addTransformation(new DynamicRotate(glm::radians(20.0f), 0.0f, 1.0f, 0.0f));
    tSun->addTransformation(new Scale(0.2f));
    DrawableObject* sunObj = new DrawableObject(mSun, shaderFactory.getAmbient(), tSun);
    sunObj->getMaterial().ambientStrength = 1.0f;
    scene5->addObject(sunObj);

    CompositeTransformation* tUFO = new CompositeTransformation();
    tUFO->addTransformation(new DynamicRotate(glm::radians(35.0f), 0.0f, 1.0f, 0.0f));
    tUFO->addTransformation(new Translate(1.2f, 0.7f, 0.0f));
    tUFO->addTransformation(new Scale(0.12f));
    scene5->addObject(new DrawableObject(mUFO, shaderFactory.getPhong(), tUFO));

    CompositeTransformation* tEarth = new CompositeTransformation();
    tEarth->addTransformation(new DynamicRotate(glm::radians(20.0f), 0.0f, 1.0f, 0.0f));
    tEarth->addTransformation(new Translate(0.5f, 0.0f, 0.0f));
    tEarth->addTransformation(new DynamicRotate(glm::radians(90.0f), 0.0f, 1.0f, 0.0f));
    tEarth->addTransformation(new Scale(0.08f));
    scene5->addObject(new DrawableObject(mEarth, shaderFactory.getPhong(), tEarth));

    CompositeTransformation* tMoon2 = new CompositeTransformation();
    tMoon2->addTransformation(new DynamicRotate(glm::radians(20.0f), 0.0f, 1.0f, 0.0f));
    tMoon2->addTransformation(new Translate(0.5f, 0.0f, 0.0f));
    tMoon2->addTransformation(new DynamicRotate(glm::radians(80.0f), 0.0f, 1.0f, 0.0f));
    tMoon2->addTransformation(new Translate(0.15f, 0.0f, 0.0f));
    tMoon2->addTransformation(new Scale(0.04f));
    scene5->addObject(new DrawableObject(mMoon, shaderFactory.getPhong(), tMoon2));

    CompositeTransformation* tMars = new CompositeTransformation();
    tMars->addTransformation(new DynamicRotate(glm::radians(15.0f), 0.0f, 1.0f, 0.0f));
    tMars->addTransformation(new Translate(0.8f, 0.0f, 0.0f));
    tMars->addTransformation(new DynamicRotate(glm::radians(80.0f), 0.0f, 1.0f, 0.0f));
    tMars->addTransformation(new Scale(0.05f));
    scene5->addObject(new DrawableObject(mMars, shaderFactory.getPhong(), tMars));

    scene5->addObject(new DrawableObject(mLogin, shaderFactory.getUI(), tLoginHUD));

    scenes.push_back(scene5);

    // 6th scene: 4 Spheres with Different Shaders 
    Scene* scene6 = new Scene();

    CompositeTransformation* tSphere6_1 = new CompositeTransformation();
    tSphere6_1->addTransformation(new Translate(-1.8f, 0.0f, -1.5f));
    tSphere6_1->addTransformation(new Scale(0.35f));
    DrawableObject* sphere6_1 = new DrawableObject(mSphere, shaderFactory.getAmbient(), tSphere6_1);
    sphere6_1->getMaterial().ambientStrength = 1.0f;
    scene6->addObject(sphere6_1);

    CompositeTransformation* tSphere6_2 = new CompositeTransformation();
    tSphere6_2->addTransformation(new Translate(-0.6f, 0.0f, -1.5f));
    tSphere6_2->addTransformation(new Scale(0.35f));
    scene6->addObject(new DrawableObject(mSphere, shaderFactory.getLambert(), tSphere6_2));

    CompositeTransformation* tSphere6_3 = new CompositeTransformation();
    tSphere6_3->addTransformation(new Translate(0.6f, 0.0f, -1.5f));
    tSphere6_3->addTransformation(new Scale(0.35f));
    scene6->addObject(new DrawableObject(mSphere, shaderFactory.getPhong(), tSphere6_3));

    CompositeTransformation* tSphere6_4 = new CompositeTransformation();
    tSphere6_4->addTransformation(new Translate(1.8f, 0.0f, -1.5f));
    tSphere6_4->addTransformation(new Scale(0.35f));
    scene6->addObject(new DrawableObject(mSphere, shaderFactory.getBlinn(), tSphere6_4));

    scene6->addObject(new DrawableObject(mLogin, shaderFactory.getUI(), tLoginHUD));

    scenes.push_back(scene6);

    // 7th scene: 4 Spheres in a Square Formation 
    Scene* scene7 = new Scene();

    CompositeTransformation* tSphere7_1 = new CompositeTransformation();
    tSphere7_1->addTransformation(new Scale(0.5f));
    tSphere7_1->addTransformation(new Translate(3.0f, 0.0f, 3.0f));
    scene7->addObject(new DrawableObject(mSphere, shaderFactory.getBlinn(), tSphere7_1));

    CompositeTransformation* tSphere7_2 = new CompositeTransformation();
    tSphere7_2->addTransformation(new Scale(0.5f));
    tSphere7_2->addTransformation(new Translate(-3.0f, 0.0f, 3.0f));
    scene7->addObject(new DrawableObject(mSphere, shaderFactory.getBlinn(), tSphere7_2));

    CompositeTransformation* tSphere7_3 = new CompositeTransformation();
    tSphere7_3->addTransformation(new Scale(0.5f));
    tSphere7_3->addTransformation(new Translate(3.0f, 0.0f, -3.0f));
    scene7->addObject(new DrawableObject(mSphere, shaderFactory.getBlinn(), tSphere7_3));

    CompositeTransformation* tSphere7_4 = new CompositeTransformation();
    tSphere7_4->addTransformation(new Scale(0.5f));
    tSphere7_4->addTransformation(new Translate(-3.0f, 0.0f, -3.0f));
    scene7->addObject(new DrawableObject(mSphere, shaderFactory.getBlinn(), tSphere7_4));

    scene7->addObject(new DrawableObject(mLogin, shaderFactory.getUI(), tLoginHUD));

    scenes.push_back(scene7);

    // 8th Scene: EB408 Scene
    Scene* scene8 = new Scene();

    CompositeTransformation* tEB408 = new CompositeTransformation();
    tEB408->addTransformation(new Translate(4.0f, -1.0f, -2.0f));
    tEB408->addTransformation(new Rotate(glm::radians(270.0f), 0.0f, 1.0f, 0.0f));
    DrawableObject* eb408Obj = new DrawableObject(mEB408, shaderFactory.getTexLambert(), tEB408);
    eb408Obj->setTexture(sceneTextures[3]);
    scene8->addObject(eb408Obj);

    CompositeTransformation* tDoor = new CompositeTransformation();
    tDoor->addTransformation(tEB408);
    tDoor->addTransformation(new Translate(-2.43f, 0.0f, 7.55f));
    tDoor->addTransformation(new Scale(1.0f));
    DrawableObject* doorObj = new DrawableObject(mDoor, shaderFactory.getTexPhong(), tDoor);
    doorObj->setTexture(sceneTextures[4]);
    scene8->addObject(doorObj);

    CompositeTransformation* tWhiteboard = new CompositeTransformation();
    tWhiteboard->addTransformation(tEB408);
    tWhiteboard->addTransformation(new Translate(-3.81f, -0.1f, 3.5f));
    tWhiteboard->addTransformation(new Scale(1.0f));
    DrawableObject* whiteboardObj = new DrawableObject(mWhiteboard, shaderFactory.getTexPhong(), tWhiteboard);
    whiteboardObj->setTexture(sceneTextures[6]);
    scene8->addObject(whiteboardObj);

    CompositeTransformation* tChandelier = new CompositeTransformation();
    tChandelier->addTransformation(new Translate(0.0f, 1.58f, -2.0f));
    tChandelier->addTransformation(new Scale(0.8f));
    DrawableObject* chandelierObj = new DrawableObject(mChandelier, shaderFactory.getTexPhong(), tChandelier);
    chandelierObj->setTexture(sceneTextures[7]);
    scene8->addObject(chandelierObj);

    CompositeTransformation* tShrekClass = new CompositeTransformation();
    tShrekClass->addTransformation(new Translate(-1.0f, -1.0f, -1.0f));
    tShrekClass->addTransformation(new Rotate(glm::radians(180.0f), 0.0f, 1.0f, 0.0f));
    tShrekClass->addTransformation(new Scale(1.0f));
    DrawableObject* shrekClassObj = new DrawableObject(mShrek, shaderFactory.getTexPhong(), tShrekClass);
    shrekClassObj->setTexture(sceneTextures[0]);
    scene8->addObject(shrekClassObj);

    CompositeTransformation* tTableShrek = new CompositeTransformation();
    tTableShrek->addTransformation(new Translate(-1.0f, -0.1425f, -2.2f));
    tTableShrek->addTransformation(new Rotate(glm::radians(90.0f), 0.0f, 1.0f, 0.0f));
    tTableShrek->addTransformation(new Scale(0.25f));
    DrawableObject* tableShrekObj = new DrawableObject(mSchoolTable, shaderFactory.getTexPhong(), tTableShrek);
    tableShrekObj->setTexture(sceneTextures[8]);
    scene8->addObject(tableShrekObj);

    CompositeTransformation* tFionaClass = new CompositeTransformation();
    tFionaClass->addTransformation(new Translate(1.0f, -1.0f, -1.0f));
    tFionaClass->addTransformation(new Rotate(glm::radians(180.0f), 0.0f, 1.0f, 0.0f));
    tFionaClass->addTransformation(new Scale(1.0f));
    DrawableObject* fionaClassObj = new DrawableObject(mFiona, shaderFactory.getTexPhong(), tFionaClass);
    fionaClassObj->setTexture(sceneTextures[1]);
    scene8->addObject(fionaClassObj);

    CompositeTransformation* tTableFiona = new CompositeTransformation();
    tTableFiona->addTransformation(new Translate(1.0f, -0.1425f, -2.2f));
    tTableFiona->addTransformation(new Rotate(glm::radians(90.0f), 0.0f, 1.0f, 0.0f));
    tTableFiona->addTransformation(new Scale(0.25f));
    DrawableObject* tableFionaObj = new DrawableObject(mSchoolTable, shaderFactory.getTexPhong(), tTableFiona);
    tableFionaObj->setTexture(sceneTextures[8]);
    scene8->addObject(tableFionaObj);

    CompositeTransformation* tSkybox8 = new CompositeTransformation();
    DrawableObject* skyboxObj8 = new DrawableObject(mSkybox, shaderFactory.getSkybox(), tSkybox8);
    skyboxObj8->setTexture(sceneTextures[5]);
    scene8->setSkybox(skyboxObj8);

    scene8->addObject(new DrawableObject(mLogin, shaderFactory.getUI(), tLoginHUD));

    scenes.push_back(scene8);

    // 9th Scene: Interactive Forest Scene with Trees, Bushes, and Login Object
    Scene* scene9 = new Scene();

    CompositeTransformation* tTeren = new CompositeTransformation();
    tTeren->addTransformation(new Translate(0.0f, -1.0f, 0.0f));
    tTeren->addTransformation(new Scale(0.4f));
    DrawableObject* terenObj = new DrawableObject(mTeren, shaderFactory.getTexAmbient(), tTeren);
    terenObj->getMaterial().ambientStrength = 0.5f;
    terenObj->setTexture(sceneTextures[9]);
    scene9->addObject(terenObj);

    for (int i = 0; i < 30; i++)
    {
        float x = -10.0f + static_cast<float>(rand()) / RAND_MAX * 20.0f;
        float z = -10.0f + static_cast<float>(rand()) / RAND_MAX * 20.0f;
        float scale = 0.05f + static_cast<float>(rand()) / RAND_MAX * 0.08f;
        float rotAngle = static_cast<float>(rand()) / RAND_MAX * 360.0f;

        CompositeTransformation* tTreeTeren = new CompositeTransformation();
        tTreeTeren->addTransformation(new Translate(x, -1.0f, z));
        tTreeTeren->addTransformation(new Rotate(glm::radians(rotAngle), 0.0f, 1.0f, 0.0f));
        tTreeTeren->addTransformation(new Scale(scale));
        scene9->addObject(new DrawableObject(mTree, shaderFactory.getTree(), tTreeTeren));
    }

    for (int i = 0; i < 20; i++)
    {
        float x = -10.0f + static_cast<float>(rand()) / RAND_MAX * 20.0f;
        float z = -10.0f + static_cast<float>(rand()) / RAND_MAX * 20.0f;
        float scale = 0.08f + static_cast<float>(rand()) / RAND_MAX * 0.12f;
        float rotAngle = static_cast<float>(rand()) / RAND_MAX * 360.0f;

        CompositeTransformation* tBushTeren = new CompositeTransformation();
        tBushTeren->addTransformation(new Translate(x, -1.0f, z));
        tBushTeren->addTransformation(new Rotate(glm::radians(rotAngle), 0.0f, 1.0f, 0.0f));
        tBushTeren->addTransformation(new Scale(scale));
        DrawableObject* bushTerenObj = new DrawableObject(mBush, shaderFactory.getAmbient(), tBushTeren, glm::vec3(0.05f, 0.35f, 0.05f));
        bushTerenObj->getMaterial().ambientStrength = 0.6f;
        scene9->addObject(bushTerenObj);
    }

    CompositeTransformation* tShrekForest = new CompositeTransformation();
    tShrekForest->addTransformation(new Translate(-2.0f, -1.0f, -2.0f));
    tShrekForest->addTransformation(new Rotate(glm::radians(45.0f), 0.0f, 1.0f, 0.0f));
    tShrekForest->addTransformation(new Scale(0.25f));
    DrawableObject* shrekForestObj = new DrawableObject(mShrek, shaderFactory.getTexAmbient(), tShrekForest);
    shrekForestObj->getMaterial().ambientStrength = 0.8f;
    shrekForestObj->setTexture(sceneTextures[0]);
    scene9->addObject(shrekForestObj);

    CompositeTransformation* tFionaForest = new CompositeTransformation();
    tFionaForest->addTransformation(new Translate(2.0f, -1.0f, -2.0f));
    tFionaForest->addTransformation(new Rotate(glm::radians(-45.0f), 0.0f, 1.0f, 0.0f));
    tFionaForest->addTransformation(new Scale(0.25f));
    DrawableObject* fionaForestObj = new DrawableObject(mFiona, shaderFactory.getTexAmbient(), tFionaForest);
    fionaForestObj->getMaterial().ambientStrength = 0.8f;
    fionaForestObj->setTexture(sceneTextures[1]);
    scene9->addObject(fionaForestObj);

    CompositeTransformation* tSkybox = new CompositeTransformation();
    DrawableObject* skyboxObj = new DrawableObject(mSkybox, shaderFactory.getSkybox(), tSkybox);
    skyboxObj->setTexture(sceneTextures[5]);
    scene9->setSkybox(skyboxObj);

    scene9->addObject(new DrawableObject(mLogin, shaderFactory.getUI(), tLoginHUD));

    scenes.push_back(scene9);

    return scenes;
}