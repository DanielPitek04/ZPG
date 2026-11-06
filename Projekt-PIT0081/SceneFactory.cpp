#include "SceneFactory.h"
#include "Translate.h"
#include "Rotate.h"
#include "DynamicRotate.h"
#include "Scale.h"
#include "CompositeTransformation.h"
#include "DrawableObject.h"
#include "Material.h"
#include "Texture.h"

#include "Models/sphere.h" 
#include "Models/PIT0081.h"
#include "Models/tree.h"  
#include "Models/bushes.h" 
#include "Models/earth.h"
#include "Models/sun.h"
#include "Models/moon.h"
#include "Models/star.h"
#include "Models/plain.h"
#include "Models/clock.h"
#include "Models/clock_pillar.h"
#include "Models/ufo.h"
#include "Models/mars.h"
#include "Models/triangle.h"
#include "Models/plainTex.h"

#include <cstdlib>
#include <ctime>

void SceneFactory::createModels(ResourceManager& rm)
{
    rm.addModel(new Model(points, sizeof(points), 6));
    rm.addModel(new Model(triangleVertices, sizeof(triangleVertices), 6));
    rm.addModel(new Model(sphere, sizeof(sphere), 6));
    rm.addModel(new Model(earth, sizeof(earth), 9));
    rm.addModel(new Model(sun, sizeof(sun), 9));
    rm.addModel(new Model(moon, sizeof(moon), 9));
    rm.addModel(new Model(star, sizeof(star), 6));
    rm.addModel(new Model(tree, sizeof(tree), 6));
    rm.addModel(new Model(bushes, sizeof(bushes), 6));
    rm.addModel(new Model(plain, sizeof(plain), 6));
    rm.addModel(new Model(clockModel, sizeof(clockModel), 9, true));
    rm.addModel(new Model(clockPillar, sizeof(clockPillar), 6));
    rm.addModel(new Model(ufo, sizeof(ufo), 9));
    rm.addModel(new Model(mars, sizeof(mars), 9));
    rm.addModel(new Model(texturedPlainVertices, sizeof(texturedPlainVertices), 8));
    rm.addModel(new Model("Models/shrek/shrek.obj"));   
    rm.addModel(new Model("Models/shrek/fiona.obj"));   
    rm.addModel(new Model("Models/shrek/toiled.obj"));
    rm.addModel(new Model("Models/skybox/skybox.obj"));
    rm.addModel(new Model("Models/EB408/EB408.obj"));
    rm.addModel(new Model("Models/door/Door.obj"));
    rm.addModel(new Model("Models/Whiteboard/Whiteboard.obj"));
    rm.addModel(new Model("Models/lightbulb/chandelier.obj"));
    rm.addModel(new Model("Models/school_table/table.obj"));
}

std::vector<Texture*> SceneFactory::createTextures(ResourceManager& rm)
{
    std::vector<std::string> skyboxFaces =
    {
        "Models/skybox/cubemap/posx.jpg",
        "Models/skybox/cubemap/negx.jpg",
        "Models/skybox/cubemap/posy.jpg",
        "Models/skybox/cubemap/negy.jpg",
        "Models/skybox/cubemap/posz.jpg",
        "Models/skybox/cubemap/negz.jpg"
    };

    std::vector<Texture*> textures =
    {
        new Texture("Models/shrek/shrek.png"),
        new Texture("Models/shrek/fiona.png"),
        new Texture("Texture/wooden_fence.png"),
        new Texture("Models/EB408/T_EB408.png"),
        new Texture("Models/door/T_door_basecolor.png"),
        new Texture(skyboxFaces),
        new Texture("Models/Whiteboard/T_Whiteboard_BaseColor.png"),
        new Texture("Models/lightbulb/Plastic_baseColor.jpg"),
        new Texture("Models/school_table/white_wood.png")
    };

    for (Texture* tex : textures)
    {
        rm.addTexture(tex);
    }

    return textures;
}

void SceneFactory::mainSceneLight(Light* light, ShaderProgram* spAmbient, ShaderProgram* spLambert, ShaderProgram* spPhong, ShaderProgram* spBlinn)
{
    light->setPosition(glm::vec3(0.0f, 0.0f, 0.0f));
    light->setColor(glm::vec3(1.0f, 1.0f, 1.0f));
    light->setAttenuation(1.0f, 0.09f, 0.032f);

    light->addObserver(spAmbient);
    light->addObserver(spLambert);
    light->addObserver(spPhong);
    light->addObserver(spBlinn);
}

void SceneFactory::forestSceneLight(Light* forestLight, ShaderProgram* spTree, ShaderProgram* spClock, ShaderProgram* spForestLambert)
{
    forestLight->setPosition(glm::vec3(0.0f, -0.2f, 0.0f));
    forestLight->setColor(glm::vec3(1.0f, 0.85f, 0.3f));
    forestLight->setAttenuation(1.0f, 1.2f, 2.5f);

    forestLight->addObserver(spTree);
    forestLight->addObserver(spClock);
    forestLight->addObserver(spForestLambert);
}

void SceneFactory::classroomSceneLight(Light* classroomLight, ShaderProgram* a, ShaderProgram* l, ShaderProgram* p, ShaderProgram* b)
{
    classroomLight->setPosition(glm::vec3(0.0f, 1.49f, -2.0f));
    classroomLight->setColor(glm::vec3(1.0f, 1.0f, 1.0f));
    classroomLight->setAttenuation(1.0f, 0.02f, 0.005f);

    classroomLight->addObserver(a);
    classroomLight->addObserver(l);
    classroomLight->addObserver(p);
    classroomLight->addObserver(b);
}

std::vector<Scene*> SceneFactory::createScenes(ResourceManager& rm, ShaderManager& sm, Camera* camera, Light* light, Light* forestLight, Light* classroomLight)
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

    std::vector<Texture*> sceneTextures = createTextures(rm);

    ShaderProgram* spBasic = sm.createProgram("shaders/basic.vert", "shaders/basic.frag", camera);
    ShaderProgram* spTree = sm.createProgram("shaders/tree.vert", "shaders/tree.frag", camera);
    ShaderProgram* spClock = sm.createProgram("shaders/clock.vert", "shaders/clock.frag", camera);
    ShaderProgram* spAmbient = sm.createProgram("shaders/shader.vert", "shaders/ambient.frag", camera);
    ShaderProgram* spLambert = sm.createProgram("shaders/shader.vert", "shaders/lambert.frag", camera);
    ShaderProgram* spPhong = sm.createProgram("shaders/shader.vert", "shaders/phong.frag", camera);
    ShaderProgram* spBlinn = sm.createProgram("shaders/shader.vert", "shaders/blinn.frag", camera);
    ShaderProgram* spForestLambert = sm.createProgram("shaders/shader.vert", "shaders/lambert.frag", camera);
    ShaderProgram* spTexture = sm.createProgram("shaders/texture.vert", "shaders/texture.frag", camera);
    ShaderProgram* spTexAmbient = sm.createProgram("shaders/texture.vert", "shaders/texture_ambient.frag", camera);
    ShaderProgram* spTexLambert = sm.createProgram("shaders/texture.vert", "shaders/texture_lambert.frag", camera);
    ShaderProgram* spTexPhong = sm.createProgram("shaders/texture.vert", "shaders/texture_phong.frag", camera);
    ShaderProgram* spTexBlinn = sm.createProgram("shaders/texture.vert", "shaders/texture_blinn.frag", camera);
    ShaderProgram* spSkybox = sm.createProgram("shaders/skybox.vert", "shaders/skybox.frag", camera);
    ShaderProgram* spUI = sm.createProgram("shaders/basic.vert", "shaders/basic.frag");
    spUI->useProgram();
    spUI->setUniform("viewMatrix", glm::mat4(1.0f));
    spUI->setUniform("projectionMatrix", glm::mat4(1.0f));
	spUI->unuseProgram();

    mainSceneLight(light, spAmbient, spLambert, spPhong, spBlinn);
    classroomSceneLight(classroomLight, spTexAmbient, spTexLambert, spTexPhong, spTexBlinn);
    forestSceneLight(forestLight, spTree, spClock, spForestLambert);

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

    // 3rd Scene: Rotating Login Object
    Scene* scene3 = new Scene();

    CompositeTransformation* tRotatingLogin = new CompositeTransformation();
    tRotatingLogin->addTransformation(new Scale(0.5f));
    tRotatingLogin->addTransformation(new DynamicRotate(glm::radians(90.0f), 0.0f, 1.0f, 0.0f));
    scene3->addObject(new DrawableObject(mLogin, spBasic, tRotatingLogin));

    scene3->addObject(new DrawableObject(mLogin, spUI, tLoginHUD));

    scenes.push_back(scene3);

	// 4th Scene: Night forest scene with firefly, moon, stars, and login object
    Scene* scene4 = new Scene();

    CompositeTransformation* tFireflyNight = new CompositeTransformation();
    tFireflyNight->addTransformation(new Translate(0.0f, -0.2f, 0.0f));
    tFireflyNight->addTransformation(new Scale(0.02f));
    DrawableObject* fireflyNightObj = new DrawableObject(mSphere, spAmbient, tFireflyNight, glm::vec3(1.0f, 1.0f, 0.0f));
    fireflyNightObj->getMaterial().ambientStrength = 1.0f;
    scene4->addObject(fireflyNightObj);

    CompositeTransformation* tMoonNight = new CompositeTransformation();
    tMoonNight->addTransformation(new Translate(0.0f, 3.5f, -8.0f));
    tMoonNight->addTransformation(new Scale(0.5f));
    DrawableObject* moonNightObj = new DrawableObject(mMoon, spAmbient, tMoonNight, glm::vec3(0.9f, 0.9f, 0.85f));
    moonNightObj->getMaterial().ambientStrength = 0.5f;
    scene4->addObject(moonNightObj);

    for (int i = 0; i < 150; i++)
    {
        float x = -15.0f + static_cast<float>(rand()) / RAND_MAX * 30.0f;
        float z = -15.0f + static_cast<float>(rand()) / RAND_MAX * 30.0f;
        float y = 2.0f + static_cast<float>(rand()) / RAND_MAX * 10.0f;

        CompositeTransformation* tStarNight = new CompositeTransformation();
        tStarNight->addTransformation(new Translate(x, y, z));
        tStarNight->addTransformation(new Scale(0.015f));
        scene4->addObject(new DrawableObject(mStar, spBasic, tStarNight));
    }

    CompositeTransformation* tGroundNight = new CompositeTransformation();
    tGroundNight->addTransformation(new Translate(0.0f, -0.5f, 0.0f));
    tGroundNight->addTransformation(new Scale(8.0f));   
    DrawableObject* groundNightObj = new DrawableObject(mGround, spForestLambert, tGroundNight, glm::vec3(0.1f, 0.5f, 0.1f));
    groundNightObj->getMaterial().ambientStrength = 0.02f;
    scene4->addObject(groundNightObj);

    for (int i = 0; i < 150; i++)
    {
        float x = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
        float z = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
        float scale = 0.05f + static_cast<float>(rand()) / RAND_MAX * 0.08f;
        float rotAngle = static_cast<float>(rand()) / RAND_MAX * 360.0f;

        CompositeTransformation* tTreeNight = new CompositeTransformation();
        tTreeNight->addTransformation(new Translate(x, -0.5f, z));
        tTreeNight->addTransformation(new Rotate(glm::radians(rotAngle), 0.0f, 1.0f, 0.0f));
        tTreeNight->addTransformation(new Scale(scale));
        scene4->addObject(new DrawableObject(mTree, spTree, tTreeNight));
    }

    for (int i = 0; i < 80; i++)
    {
        float x = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
        float z = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
        float scale = 0.08f + static_cast<float>(rand()) / RAND_MAX * 0.12f;
        float rotAngle = static_cast<float>(rand()) / RAND_MAX * 360.0f;

        CompositeTransformation* tBushNight = new CompositeTransformation();
        tBushNight->addTransformation(new Translate(x, -0.5f, z));
        tBushNight->addTransformation(new Rotate(glm::radians(rotAngle), 0.0f, 1.0f, 0.0f));
        tBushNight->addTransformation(new Scale(scale));
        DrawableObject* bushNightObj = new DrawableObject(mBush, spForestLambert, tBushNight, glm::vec3(0.05f, 0.35f, 0.05f));
        bushNightObj->getMaterial().ambientStrength = 0.02f;
        scene4->addObject(bushNightObj);
    }

    CompositeTransformation* tPillarNight1 = new CompositeTransformation();
    tPillarNight1->addTransformation(new Translate(6.5f, -0.1f, 0.0f));
    tPillarNight1->addTransformation(new Rotate(glm::radians(-90.0f), 1.0f, 0.0f, 0.0f));
    tPillarNight1->addTransformation(new Scale(0.45f, 0.45f, 0.4f));
    DrawableObject* pillarNightObj1 = new DrawableObject(mPillar, spForestLambert, tPillarNight1, glm::vec3(0.4f, 0.4f, 0.4f));
    pillarNightObj1->getMaterial().ambientStrength = 0.02f;
    scene4->addObject(pillarNightObj1);

    CompositeTransformation* tClockNight1 = new CompositeTransformation();
    tClockNight1->addTransformation(new Translate(6.5f, 0.01f, 0.02f));
    tClockNight1->addTransformation(new Rotate(glm::radians(180.0f), 0.0f, 1.0f, 0.0f));
    tClockNight1->addTransformation(new Scale(-0.10f, 0.10f, 0.10f));
    scene4->addObject(new DrawableObject(mClock, spClock, tClockNight1));

    CompositeTransformation* tPillarNight2 = new CompositeTransformation();
    tPillarNight2->addTransformation(new Translate(-6.5f, -0.1f, 2.0f));
    tPillarNight2->addTransformation(new Rotate(glm::radians(-90.0f), 1.0f, 0.0f, 0.0f));
    tPillarNight2->addTransformation(new Scale(0.45f, 0.45f, 0.4f));
    DrawableObject* pillarNightObj2 = new DrawableObject(mPillar, spForestLambert, tPillarNight2, glm::vec3(0.4f, 0.4f, 0.4f));
    pillarNightObj2->getMaterial().ambientStrength = 0.02f;
    scene4->addObject(pillarNightObj2);

    CompositeTransformation* tClockNight2 = new CompositeTransformation();
    tClockNight2->addTransformation(new Translate(-6.5f, 0.01f, 2.02f));
    tClockNight2->addTransformation(new Rotate(glm::radians(180.0f), 0.0f, 1.0f, 0.0f));
    tClockNight2->addTransformation(new Scale(-0.10f, 0.10f, 0.10f));
    scene4->addObject(new DrawableObject(mClock, spClock, tClockNight2));

    scene4->addObject(new DrawableObject(mLogin, spUI, tLoginHUD));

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
        scene5->addObject(new DrawableObject(mStar, spBasic, tStar));
    }

    CompositeTransformation* tSun = new CompositeTransformation();
    tSun->addTransformation(new DynamicRotate(glm::radians(20.0f), 0.0f, 1.0f, 0.0f));
    tSun->addTransformation(new Scale(0.2f));
    DrawableObject* sunObj = new DrawableObject(mSun, spAmbient, tSun);
    sunObj->getMaterial().ambientStrength = 1.0f;
    scene5->addObject(sunObj);

    CompositeTransformation* tUFO = new CompositeTransformation();
    tUFO->addTransformation(new DynamicRotate(glm::radians(35.0f), 0.0f, 1.0f, 0.0f));
    tUFO->addTransformation(new Translate(1.2f, 0.7f, 0.0f));
    tUFO->addTransformation(new Scale(0.12f));
    scene5->addObject(new DrawableObject(mUFO, spPhong, tUFO));

    CompositeTransformation* tEarth = new CompositeTransformation();
    tEarth->addTransformation(new DynamicRotate(glm::radians(20.0f), 0.0f, 1.0f, 0.0f));
    tEarth->addTransformation(new Translate(0.5f, 0.0f, 0.0f));
    tEarth->addTransformation(new DynamicRotate(glm::radians(90.0f), 0.0f, 1.0f, 0.0f));
    tEarth->addTransformation(new Scale(0.08f));
    scene5->addObject(new DrawableObject(mEarth, spPhong, tEarth));

    CompositeTransformation* tMoon2 = new CompositeTransformation();
    tMoon2->addTransformation(new DynamicRotate(glm::radians(20.0f), 0.0f, 1.0f, 0.0f));
    tMoon2->addTransformation(new Translate(0.5f, 0.0f, 0.0f));
    tMoon2->addTransformation(new DynamicRotate(glm::radians(80.0f), 0.0f, 1.0f, 0.0f));
    tMoon2->addTransformation(new Translate(0.15f, 0.0f, 0.0f));
    tMoon2->addTransformation(new Scale(0.04f));
    scene5->addObject(new DrawableObject(mMoon, spPhong, tMoon2));

    CompositeTransformation* tMars = new CompositeTransformation();
    tMars->addTransformation(new DynamicRotate(glm::radians(15.0f), 0.0f, 1.0f, 0.0f));
    tMars->addTransformation(new Translate(0.8f, 0.0f, 0.0f));
    tMars->addTransformation(new DynamicRotate(glm::radians(80.0f), 0.0f, 1.0f, 0.0f));
    tMars->addTransformation(new Scale(0.05f));
    scene5->addObject(new DrawableObject(mMars, spPhong, tMars));

    scene5->addObject(new DrawableObject(mLogin, spUI, tLoginHUD));

    scenes.push_back(scene5);

    // 6th scene: 4 Spheres with Different Shaders 
    Scene* scene6 = new Scene();

    CompositeTransformation* tSphere6_1 = new CompositeTransformation();
    tSphere6_1->addTransformation(new Translate(-1.8f, 0.0f, -1.5f));
    tSphere6_1->addTransformation(new Scale(0.35f));
    DrawableObject* sphere6_1 = new DrawableObject(mSphere, spAmbient, tSphere6_1);
    sphere6_1->getMaterial().ambientStrength = 1.0f;
    scene6->addObject(sphere6_1);

    CompositeTransformation* tSphere6_2 = new CompositeTransformation();
    tSphere6_2->addTransformation(new Translate(-0.6f, 0.0f, -1.5f));
    tSphere6_2->addTransformation(new Scale(0.35f));
    scene6->addObject(new DrawableObject(mSphere, spLambert, tSphere6_2));

    CompositeTransformation* tSphere6_3 = new CompositeTransformation();
    tSphere6_3->addTransformation(new Translate(0.6f, 0.0f, -1.5f));
    tSphere6_3->addTransformation(new Scale(0.35f));
    scene6->addObject(new DrawableObject(mSphere, spPhong, tSphere6_3));

    CompositeTransformation* tSphere6_4 = new CompositeTransformation();
    tSphere6_4->addTransformation(new Translate(1.8f, 0.0f, -1.5f));
    tSphere6_4->addTransformation(new Scale(0.35f));
    scene6->addObject(new DrawableObject(mSphere, spBlinn, tSphere6_4));

    scene6->addObject(new DrawableObject(mLogin, spUI, tLoginHUD));

    scenes.push_back(scene6);

    // 7th scene: 4 Spheres in a Square Formation 
    Scene* scene7 = new Scene();

    CompositeTransformation* tSphere7_1 = new CompositeTransformation();
    tSphere7_1->addTransformation(new Scale(0.5f));
    tSphere7_1->addTransformation(new Translate(3.0f, 0.0f, 3.0f));
    scene7->addObject(new DrawableObject(mSphere, spBlinn, tSphere7_1));

    CompositeTransformation* tSphere7_2 = new CompositeTransformation();
    tSphere7_2->addTransformation(new Scale(0.5f));
    tSphere7_2->addTransformation(new Translate(-3.0f, 0.0f, 3.0f));
    scene7->addObject(new DrawableObject(mSphere, spBlinn, tSphere7_2));

    CompositeTransformation* tSphere7_3 = new CompositeTransformation();
    tSphere7_3->addTransformation(new Scale(0.5f));
    tSphere7_3->addTransformation(new Translate(3.0f, 0.0f, -3.0f));
    scene7->addObject(new DrawableObject(mSphere, spBlinn, tSphere7_3));

    CompositeTransformation* tSphere7_4 = new CompositeTransformation();
    tSphere7_4->addTransformation(new Scale(0.5f));
    tSphere7_4->addTransformation(new Translate(-3.0f, 0.0f, -3.0f));
    scene7->addObject(new DrawableObject(mSphere, spBlinn, tSphere7_4));

    scene7->addObject(new DrawableObject(mLogin, spUI, tLoginHUD));

    scenes.push_back(scene7);

	// 8th Scene: Shrek and Fiona with Textured Plain and Skybox
    Scene* scene8 = new Scene();

    CompositeTransformation* tShrek = new CompositeTransformation();
    tShrek->addTransformation(new Translate(-1.0f, -1.0f, -3.5f));
    tShrek->addTransformation(new Scale(1.0f));
    DrawableObject* shrekObj = new DrawableObject(mShrek, spTexture, tShrek);
    shrekObj->setTexture(sceneTextures[0]);
    scene8->addObject(shrekObj);

    CompositeTransformation* tFiona = new CompositeTransformation();
    tFiona->addTransformation(new Translate(1.0f, -1.0f, -3.5f));
    tFiona->addTransformation(new Scale(1.0f)); 
    DrawableObject* fionaObj = new DrawableObject(mFiona, spTexture, tFiona);
    fionaObj->setTexture(sceneTextures[1]);
    scene8->addObject(fionaObj);

    CompositeTransformation* tTexturedPlain = new CompositeTransformation();
    tTexturedPlain->addTransformation(new Translate(0.0f, -1.0f, -3.5f));
    tTexturedPlain->addTransformation(new Scale(2.0f));
    DrawableObject* texturedPlainObj = new DrawableObject(mTexturedPlain, spTexture, tTexturedPlain);
    texturedPlainObj->setTexture(sceneTextures[2]);
    scene8->addObject(texturedPlainObj);

    CompositeTransformation* tSkybox = new CompositeTransformation();
    DrawableObject* skyboxObj = new DrawableObject(mSkybox, spSkybox, tSkybox);
    skyboxObj->setTexture(sceneTextures[5]);
    scene8->setSkybox(skyboxObj);

    scene8->addObject(new DrawableObject(mLogin, spUI, tLoginHUD));

    scenes.push_back(scene8);

	// 9th Scene: EB408 Scene
	Scene* scene9 = new Scene();

    CompositeTransformation* tEB408 = new CompositeTransformation();
    tEB408->addTransformation(new Translate(4.0f, -1.0f, -2.0f));
    tEB408->addTransformation(new Rotate(glm::radians(270.0f), 0.0f, 1.0f, 0.0f));
    DrawableObject* eb408Obj = new DrawableObject(mEB408, spTexLambert, tEB408);
    eb408Obj->setTexture(sceneTextures[3]);
    scene9->addObject(eb408Obj);

    CompositeTransformation* tDoor = new CompositeTransformation();
    tDoor->addTransformation(tEB408);
    tDoor->addTransformation(new Translate(-2.43f, 0.0f, 7.55f)); 
    tDoor->addTransformation(new Scale(1.0f));
    DrawableObject* doorObj = new DrawableObject(mDoor, spTexPhong, tDoor);
    doorObj->setTexture(sceneTextures[4]);
    scene9->addObject(doorObj);

    CompositeTransformation* tWhiteboard = new CompositeTransformation();
    tWhiteboard->addTransformation(tEB408);
    tWhiteboard->addTransformation(new Translate(-3.81f, -0.1f, 3.5f)); 
    tWhiteboard->addTransformation(new Scale(1.0f));
    DrawableObject* whiteboardObj = new DrawableObject(mWhiteboard, spTexPhong, tWhiteboard);
    whiteboardObj->setTexture(sceneTextures[6]);
    scene9->addObject(whiteboardObj);

    CompositeTransformation* tChandelier = new CompositeTransformation();
    tChandelier->addTransformation(new Translate(0.0f, 1.58f, -2.0f));
    tChandelier->addTransformation(new Scale(0.8f)); 
    DrawableObject* chandelierObj = new DrawableObject(mChandelier, spTexPhong, tChandelier);
    chandelierObj->setTexture(sceneTextures[7]); 
    scene9->addObject(chandelierObj);

    CompositeTransformation* tShrekClass = new CompositeTransformation();
    tShrekClass->addTransformation(new Translate(-1.0f, -1.0f, -1.0f)); 
	tShrekClass->addTransformation(new Rotate(glm::radians(180.0f), 0.0f, 1.0f, 0.0f));
    tShrekClass->addTransformation(new Scale(1.0f)); 
    DrawableObject* shrekClassObj = new DrawableObject(mShrek, spTexPhong, tShrekClass);
    shrekClassObj->setTexture(sceneTextures[0]); 
    scene9->addObject(shrekClassObj);

    CompositeTransformation* tTableShrek = new CompositeTransformation();
    tTableShrek->addTransformation(new Translate(-1.0f, -0.1425f, -2.2f));
    tTableShrek->addTransformation(new Rotate(glm::radians(90.0f), 0.0f, 1.0f, 0.0f)); 
    tTableShrek->addTransformation(new Scale(0.25f)); 
    DrawableObject* tableShrekObj = new DrawableObject(mSchoolTable, spTexPhong, tTableShrek);
    tableShrekObj->setTexture(sceneTextures[8]);
    scene9->addObject(tableShrekObj);

    CompositeTransformation* tFionaClass = new CompositeTransformation();
    tFionaClass->addTransformation(new Translate(1.0f, -1.0f, -1.0f)); 
	tFionaClass->addTransformation(new Rotate(glm::radians(180.0f), 0.0f, 1.0f, 0.0f));
    tFionaClass->addTransformation(new Scale(1.0f)); 
    DrawableObject* fionaClassObj = new DrawableObject(mFiona, spTexPhong, tFionaClass);
    fionaClassObj->setTexture(sceneTextures[1]); 
    scene9->addObject(fionaClassObj);

    CompositeTransformation* tTableFiona = new CompositeTransformation();
    tTableFiona->addTransformation(new Translate(1.0f, -0.1425f, -2.2f)); 
    tTableFiona->addTransformation(new Rotate(glm::radians(90.0f), 0.0f, 1.0f, 0.0f));
    tTableFiona->addTransformation(new Scale(0.25f)); 
    DrawableObject* tableFionaObj = new DrawableObject(mSchoolTable, spTexPhong, tTableFiona);
    tableFionaObj->setTexture(sceneTextures[8]);
    scene9->addObject(tableFionaObj);

    CompositeTransformation* tSkybox9 = new CompositeTransformation();
    DrawableObject* skyboxObj9 = new DrawableObject(mSkybox, spSkybox, tSkybox9);
    skyboxObj9->setTexture(sceneTextures[5]);
    scene9->setSkybox(skyboxObj9);

	scene9->addObject(new DrawableObject(mLogin, spUI, tLoginHUD));

	scenes.push_back(scene9);

    return scenes;
}