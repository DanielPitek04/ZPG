#include "SceneFactory.h"
#include "ModelFactory.h"
#include "TextureFactory.h"
#include "LightFactory.h"

#include "Translate.h"
#include "Rotate.h"
#include "DynamicRotate.h"
#include "DynamicTranslate.h"
#include "DynamicBezier.h"
#include "BezierControlPoint.h"
#include "Scale.h"
#include "DrawableObject.h"
#include "Material.h"

#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <cstdlib>
#include <ctime>

CompositeTransformation* SceneFactory::createLoginHUD()
{
    CompositeTransformation* tLoginHUD = new CompositeTransformation();
    tLoginHUD->addTransformation(new Translate(0.75f, 0.8f, 0.0f));
    tLoginHUD->addTransformation(new Scale(0.15f));
    return tLoginHUD;
}

std::vector<Scene*> SceneFactory::createScenes(ResourceManager& rm, ShaderManager& sm, Camera* camera, Light* light, Light* classroomLight)
{
    srand(static_cast<unsigned int>(time(nullptr)));
    std::vector<Scene*> scenes;

    ModelFactory::createModels(rm);

    std::vector<Texture*> sceneTextures = TextureFactory::createTextures(rm);

    ShaderFactory shaderFactory;
    shaderFactory.createShaders(sm, camera);

    LightFactory::createMainLight(light, shaderFactory.getAmbient(), shaderFactory.getLambert(), shaderFactory.getPhong(), shaderFactory.getBlinn());
    LightFactory::createClassroomLight(classroomLight, shaderFactory.getTexAmbient(), shaderFactory.getTexLambert(), shaderFactory.getTexPhong(), shaderFactory.getTexBlinn());

    scenes.push_back(createScene1(rm, shaderFactory, createLoginHUD()));
    scenes.push_back(createScene2(rm, shaderFactory, createLoginHUD()));
    scenes.push_back(createScene3(rm, shaderFactory, createLoginHUD()));
    scenes.push_back(createScene4(rm, shaderFactory, camera, sceneTextures, createLoginHUD()));
    scenes.push_back(createScene5(rm, shaderFactory, sceneTextures, createLoginHUD()));
    scenes.push_back(createScene6(rm, shaderFactory, createLoginHUD()));
    scenes.push_back(createScene7(rm, shaderFactory, sceneTextures, createLoginHUD()));
    scenes.push_back(createScene8(rm, shaderFactory, sceneTextures, createLoginHUD()));
    scenes.push_back(createScene9(rm, shaderFactory, sceneTextures, createLoginHUD()));

    return scenes;
}

Scene* SceneFactory::createScene1(ResourceManager& rm, ShaderFactory& shaderFactory, CompositeTransformation* tLoginHUD)
{
    Scene* scene1 = new Scene();

    CompositeTransformation* tTriangle1 = new CompositeTransformation();
    tTriangle1->addTransformation(new Translate(0.2f, 0.0f, 0.0f));
    tTriangle1->addTransformation(new Rotate(glm::radians(90.0f), 0.0f, 0.0f, 1.0f));
    scene1->addObject(new DrawableObject(rm.getModel(1), shaderFactory.getBasic(), tTriangle1));

    scene1->addObject(new DrawableObject(rm.getModel(0), shaderFactory.getUI(), tLoginHUD));

    return scene1;
}

Scene* SceneFactory::createScene2(ResourceManager& rm, ShaderFactory& shaderFactory, CompositeTransformation* tLoginHUD)
{
    Scene* scene2 = new Scene();

    CompositeTransformation* tSphere = new CompositeTransformation();
    tSphere->addTransformation(new Scale(0.5f));
    scene2->addObject(new DrawableObject(rm.getModel(2), shaderFactory.getBasic(), tSphere));

    scene2->addObject(new DrawableObject(rm.getModel(0), shaderFactory.getUI(), tLoginHUD));

    return scene2;
}

Scene* SceneFactory::createScene3(ResourceManager& rm, ShaderFactory& shaderFactory, CompositeTransformation* tLoginHUD)
{
    Scene* scene3 = new Scene();

    CompositeTransformation* tRotatingLogin = new CompositeTransformation();
    tRotatingLogin->addTransformation(new Scale(0.5f));
    tRotatingLogin->addTransformation(new DynamicRotate(glm::radians(90.0f), 0.0f, 1.0f, 0.0f));
    scene3->addObject(new DrawableObject(rm.getModel(0), shaderFactory.getBasic(), tRotatingLogin));

    scene3->addObject(new DrawableObject(rm.getModel(0), shaderFactory.getUI(), tLoginHUD));

    return scene3;
}

Scene* SceneFactory::createScene4(ResourceManager& rm, ShaderFactory& shaderFactory, Camera* camera, const std::vector<Texture*>& sceneTextures, CompositeTransformation* tLoginHUD)
{
    Scene* scene4 = new Scene();
    LightFactory::createFireflies(scene4, rm.getModel(25), shaderFactory.getTexAmbient(), 4, sceneTextures[11]);
    LightFactory::createCrystalLights(scene4, rm.getModel(30), shaderFactory.getTexAmbient(), 3, sceneTextures[16]);
    LightFactory::createFlashlight(scene4, camera);

    CompositeTransformation* tTerenNight = new CompositeTransformation();
    tTerenNight->addTransformation(new Translate(0.0f, -0.5f, 0.0f));
    tTerenNight->addTransformation(new Scale(0.4f));
    DrawableObject* terenNightObj = new DrawableObject(rm.getModel(24), shaderFactory.getTexPhongMulti(), tTerenNight);
    terenNightObj->getMaterial().ambientStrength = 0.03f;
    terenNightObj->getMaterial().specularStrength = 0.0f;
    terenNightObj->getMaterial().uvScale = 10.0f;
    terenNightObj->setTexture(sceneTextures[9]);
    scene4->addObject(terenNightObj);

    CompositeTransformation* tMoonNight = new CompositeTransformation();
    tMoonNight->addTransformation(new Translate(0.0f, 8.5f, -18.0f));
    tMoonNight->addTransformation(new Scale(0.85f));
    DrawableObject* moonNightObj = new DrawableObject(rm.getModel(5), shaderFactory.getAmbient(), tMoonNight, glm::vec3(0.9f, 0.9f, 0.85f));
    moonNightObj->getMaterial().ambientStrength = 0.8f;
    scene4->addObject(moonNightObj);

    std::vector<glm::mat4> treeMatrices;
    treeMatrices.reserve(85);
    for (int i = 0; i < 85; i++)
    {
        float x = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
        float z = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
        float scale = 0.05f + static_cast<float>(rand()) / RAND_MAX * 0.08f;
        float rotAngle = static_cast<float>(rand()) / RAND_MAX * 360.0f;

        glm::mat4 m(1.0f);
        m = glm::translate(m, glm::vec3(x, -0.5f, z));
        m = glm::rotate(m, glm::radians(rotAngle), glm::vec3(0.0f, 1.0f, 0.0f));
        m = glm::scale(m, glm::vec3(scale));
        treeMatrices.push_back(m);
    }
    scene4->addInstancedObject(rm.getModel(7), shaderFactory.getPhongMultiTreeInstanced(), treeMatrices, nullptr, glm::vec3(1.0f), false, 0.05f, 0.0f);

    std::vector<glm::mat4> bushMatrices;
    bushMatrices.reserve(70);
    for (int i = 0; i < 70; i++)
    {
        float x = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
        float z = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
        float scale = 0.22f + static_cast<float>(rand()) / RAND_MAX * 0.25f;
        float rotAngle = static_cast<float>(rand()) / RAND_MAX * 360.0f;

        glm::mat4 m(1.0f);
        m = glm::translate(m, glm::vec3(x, -0.5f, z));
        m = glm::rotate(m, glm::radians(rotAngle), glm::vec3(0.0f, 1.0f, 0.0f));
        m = glm::scale(m, glm::vec3(scale));
        bushMatrices.push_back(m);
    }
    scene4->addInstancedObject(rm.getModel(8), shaderFactory.getPhongMultiInstanced(), bushMatrices, nullptr, glm::vec3(0.08f, 0.45f, 0.08f), true, 0.08f, 0.0f);

    std::vector<glm::mat4> mushroomMatrices;
    mushroomMatrices.reserve(45);
    for (int i = 0; i < 45; i++)
    {
        float x = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
        float z = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
        float scale = 0.002f + static_cast<float>(rand()) / RAND_MAX * 0.002f;
        float rotAngle = static_cast<float>(rand()) / RAND_MAX * 360.0f;

        glm::mat4 m(1.0f);
        m = glm::translate(m, glm::vec3(x, -0.5f, z));
        m = glm::rotate(m, glm::radians(rotAngle), glm::vec3(0.0f, 1.0f, 0.0f));
        m = glm::scale(m, glm::vec3(scale));
        mushroomMatrices.push_back(m);
    }
    scene4->addInstancedObject(rm.getModel(28), shaderFactory.getTexPhongMultiInstanced(), mushroomMatrices, sceneTextures[14], glm::vec3(1.0f), false, 0.10f, 0.1f);

    std::vector<glm::mat4> stoneMatrices;
    stoneMatrices.reserve(10);
    for (int i = 0; i < 10; i++)
    {
        float x = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
        float z = -6.0f + static_cast<float>(rand()) / RAND_MAX * 12.0f;
        float scale = 0.001f + static_cast<float>(rand()) / RAND_MAX * 0.001f;
        float rotAngle = static_cast<float>(rand()) / RAND_MAX * 360.0f;

        glm::mat4 m(1.0f);
        m = glm::translate(m, glm::vec3(x, -0.5f, z));
        m = glm::rotate(m, glm::radians(rotAngle), glm::vec3(0.0f, 1.0f, 0.0f));
        m = glm::scale(m, glm::vec3(scale));
        stoneMatrices.push_back(m);
    }
    scene4->addInstancedObject(rm.getModel(29), shaderFactory.getTexPhongMultiInstanced(), stoneMatrices, sceneTextures[15], glm::vec3(1.0f), false, 0.07f, 0.05f);

    for (int i = 0; i < 3; i++)
    {
        float x = -4.0f + static_cast<float>(rand()) / RAND_MAX * 8.0f;
        float z = -4.0f + static_cast<float>(rand()) / RAND_MAX * 8.0f;
        float scale = 0.6f + static_cast<float>(rand()) / RAND_MAX * 0.2f;
        float rotSpeed = -20.0f + static_cast<float>(rand()) / RAND_MAX * 40.0f;

        DynamicTranslate* dynMove = new DynamicTranslate(glm::vec3(x, -0.5f, z), 3.5f);
        dynMove->setFlyHeight(0.0f);
        CompositeTransformation* tMonsterNight = new CompositeTransformation();
        tMonsterNight->addTransformation(dynMove);
        tMonsterNight->addTransformation(new DynamicRotate(glm::radians(rotSpeed), 0.0f, 1.0f, 0.0f));
        tMonsterNight->addTransformation(new Scale(scale));
        DrawableObject* monsterNightObj = new DrawableObject(rm.getModel(27), shaderFactory.getTexPhongMulti(), tMonsterNight);
        monsterNightObj->getMaterial().ambientStrength = 0.14f;
        monsterNightObj->getMaterial().specularStrength = 0.1f;
        monsterNightObj->setTexture(sceneTextures[13]);
        scene4->addObject(monsterNightObj);
    }

    CompositeTransformation* tUfoNight = new CompositeTransformation();
    tUfoNight->addTransformation(new DynamicRotate(glm::radians(25.0f), 0.0f, 1.0f, 0.0f));
    tUfoNight->addTransformation(new Translate(0.0f, 4.5f, -7.5f));
    tUfoNight->addTransformation(new Scale(0.70f));
    DrawableObject* ufoNightObj = new DrawableObject(rm.getModel(12), shaderFactory.getPhongMulti(), tUfoNight, glm::vec3(0.75f, 0.85f, 0.95f));
    ufoNightObj->getMaterial().ambientStrength = 0.25f;
    scene4->addObject(ufoNightObj);

    CompositeTransformation* tCabinNight = new CompositeTransformation();
    tCabinNight->addTransformation(new Translate(-7.2f, -0.15f, 2.5f));
    tCabinNight->addTransformation(new Rotate(glm::radians(30.0f), 0.0f, 1.0f, 0.0f));
    tCabinNight->addTransformation(new Scale(0.4f));
    DrawableObject* cabinNightObj = new DrawableObject(rm.getModel(26), shaderFactory.getTexPhongMulti(), tCabinNight);
    cabinNightObj->getMaterial().ambientStrength = 0.08f;
    cabinNightObj->getMaterial().specularStrength = 0.1f;
    cabinNightObj->setTexture(sceneTextures[12]);
    scene4->addObject(cabinNightObj);

    CompositeTransformation* tPillarNight1 = new CompositeTransformation();
    tPillarNight1->addTransformation(new Translate(6.5f, -0.1f, 0.0f));
    tPillarNight1->addTransformation(new Rotate(glm::radians(-90.0f), 1.0f, 0.0f, 0.0f));
    tPillarNight1->addTransformation(new Scale(0.45f, 0.45f, 0.4f));
    DrawableObject* pillarNightObj1 = new DrawableObject(rm.getModel(11), shaderFactory.getPhongMulti(), tPillarNight1, glm::vec3(0.4f, 0.4f, 0.4f));
    pillarNightObj1->getMaterial().ambientStrength = 0.05f;
    scene4->addObject(pillarNightObj1);

    CompositeTransformation* tClockNight1 = new CompositeTransformation();
    tClockNight1->addTransformation(new Translate(6.5f, 0.01f, 0.02f));
    tClockNight1->addTransformation(new Rotate(glm::radians(180.0f), 0.0f, 1.0f, 0.0f));
    tClockNight1->addTransformation(new Scale(-0.10f, 0.10f, 0.10f));
    scene4->addObject(new DrawableObject(rm.getModel(10), shaderFactory.getPhongMultiClock(), tClockNight1));

    CompositeTransformation* tPillarNight2 = new CompositeTransformation();
    tPillarNight2->addTransformation(new Translate(-6.5f, -0.1f, 2.0f));
    tPillarNight2->addTransformation(new Rotate(glm::radians(-90.0f), 1.0f, 0.0f, 0.0f));
    tPillarNight2->addTransformation(new Scale(0.45f, 0.45f, 0.4f));
    DrawableObject* pillarNightObj2 = new DrawableObject(rm.getModel(11), shaderFactory.getPhongMulti(), tPillarNight2, glm::vec3(0.4f, 0.4f, 0.4f));
    pillarNightObj2->getMaterial().ambientStrength = 0.05f;
    scene4->addObject(pillarNightObj2);

    CompositeTransformation* tClockNight2 = new CompositeTransformation();
    tClockNight2->addTransformation(new Translate(-6.5f, 0.01f, 2.02f));
    tClockNight2->addTransformation(new Rotate(glm::radians(180.0f), 0.0f, 1.0f, 0.0f));
    tClockNight2->addTransformation(new Scale(-0.10f, 0.10f, 0.10f));
    scene4->addObject(new DrawableObject(rm.getModel(10), shaderFactory.getPhongMultiClock(), tClockNight2));

    CompositeTransformation* tNightSkybox = new CompositeTransformation();
    DrawableObject* nightSkyboxObj = new DrawableObject(rm.getModel(18), shaderFactory.getSkybox(), tNightSkybox);
    nightSkyboxObj->setTexture(sceneTextures[10]);
    scene4->setSkybox(nightSkyboxObj);

    scene4->addObject(new DrawableObject(rm.getModel(0), shaderFactory.getUI(), tLoginHUD));

    return scene4;
}

Scene* SceneFactory::createScene5(ResourceManager& rm, ShaderFactory& shaderFactory, const std::vector<Texture*>& sceneTextures, CompositeTransformation* tLoginHUD)
{
    Scene* scene5 = new Scene();

    CompositeTransformation* tSun = new CompositeTransformation();
    tSun->addTransformation(new DynamicRotate(glm::radians(20.0f), 0.0f, 1.0f, 0.0f));
    tSun->addTransformation(new Scale(0.2f));
    DrawableObject* sunObj = new DrawableObject(rm.getModel(4), shaderFactory.getAmbient(), tSun);
    sunObj->getMaterial().ambientStrength = 1.0f;
    scene5->addObject(sunObj);

    CompositeTransformation* tUFO = new CompositeTransformation();
    tUFO->addTransformation(new DynamicRotate(glm::radians(35.0f), 0.0f, 1.0f, 0.0f));
    tUFO->addTransformation(new Translate(1.2f, 0.7f, 0.0f));
    tUFO->addTransformation(new Scale(0.12f));
    scene5->addObject(new DrawableObject(rm.getModel(12), shaderFactory.getPhong(), tUFO));

    CompositeTransformation* tEarth = new CompositeTransformation();
    tEarth->addTransformation(new DynamicRotate(glm::radians(20.0f), 0.0f, 1.0f, 0.0f));
    tEarth->addTransformation(new Translate(0.5f, 0.0f, 0.0f));
    tEarth->addTransformation(new DynamicRotate(glm::radians(90.0f), 0.0f, 1.0f, 0.0f));
    tEarth->addTransformation(new Scale(0.08f));
    scene5->addObject(new DrawableObject(rm.getModel(3), shaderFactory.getPhong(), tEarth));

    CompositeTransformation* tMoon2 = new CompositeTransformation();
    tMoon2->addTransformation(new DynamicRotate(glm::radians(20.0f), 0.0f, 1.0f, 0.0f));
    tMoon2->addTransformation(new Translate(0.5f, 0.0f, 0.0f));
    tMoon2->addTransformation(new DynamicRotate(glm::radians(80.0f), 0.0f, 1.0f, 0.0f));
    tMoon2->addTransformation(new Translate(0.15f, 0.0f, 0.0f));
    tMoon2->addTransformation(new Scale(0.04f));
    scene5->addObject(new DrawableObject(rm.getModel(5), shaderFactory.getPhong(), tMoon2));

    CompositeTransformation* tMars = new CompositeTransformation();
    tMars->addTransformation(new DynamicRotate(glm::radians(15.0f), 0.0f, 1.0f, 0.0f));
    tMars->addTransformation(new Translate(0.8f, 0.0f, 0.0f));
    tMars->addTransformation(new DynamicRotate(glm::radians(80.0f), 0.0f, 1.0f, 0.0f));
    tMars->addTransformation(new Scale(0.05f));
    scene5->addObject(new DrawableObject(rm.getModel(13), shaderFactory.getPhong(), tMars));

    CompositeTransformation* tNightSkybox = new CompositeTransformation();
    DrawableObject* nightSkyboxObj = new DrawableObject(rm.getModel(18), shaderFactory.getSkybox(), tNightSkybox);
    nightSkyboxObj->setTexture(sceneTextures[10]);
    scene5->setSkybox(nightSkyboxObj);

    scene5->addObject(new DrawableObject(rm.getModel(0), shaderFactory.getUI(), tLoginHUD));

    return scene5;
}

Scene* SceneFactory::createScene6(ResourceManager& rm, ShaderFactory& shaderFactory, CompositeTransformation* tLoginHUD)
{
    Scene* scene6 = new Scene();
    Model* mSphere = rm.getModel(2);

    CompositeTransformation* tSphere6_1 = new CompositeTransformation();
    tSphere6_1->addTransformation(new Scale(0.5f));
    tSphere6_1->addTransformation(new Translate(3.0f, 0.0f, 3.0f));
    scene6->addObject(new DrawableObject(mSphere, shaderFactory.getBlinn(), tSphere6_1));

    CompositeTransformation* tSphere6_2 = new CompositeTransformation();
    tSphere6_2->addTransformation(new Scale(0.5f));
    tSphere6_2->addTransformation(new Translate(-3.0f, 0.0f, 3.0f));
    scene6->addObject(new DrawableObject(mSphere, shaderFactory.getBlinn(), tSphere6_2));

    CompositeTransformation* tSphere6_3 = new CompositeTransformation();
    tSphere6_3->addTransformation(new Scale(0.5f));
    tSphere6_3->addTransformation(new Translate(3.0f, 0.0f, -3.0f));
    scene6->addObject(new DrawableObject(mSphere, shaderFactory.getBlinn(), tSphere6_3));

    CompositeTransformation* tSphere6_4 = new CompositeTransformation();
    tSphere6_4->addTransformation(new Scale(0.5f));
    tSphere6_4->addTransformation(new Translate(-3.0f, 0.0f, -3.0f));
    scene6->addObject(new DrawableObject(mSphere, shaderFactory.getBlinn(), tSphere6_4));

    scene6->addObject(new DrawableObject(rm.getModel(0), shaderFactory.getUI(), tLoginHUD));

    return scene6;
}

Scene* SceneFactory::createScene7(ResourceManager& rm, ShaderFactory& shaderFactory, const std::vector<Texture*>& sceneTextures, CompositeTransformation* tLoginHUD)
{
    Scene* scene7 = new Scene();

    CompositeTransformation* tEB408 = new CompositeTransformation();
    tEB408->addTransformation(new Translate(4.0f, -1.0f, -2.0f));
    tEB408->addTransformation(new Rotate(glm::radians(270.0f), 0.0f, 1.0f, 0.0f));
    DrawableObject* eb408Obj = new DrawableObject(rm.getModel(19), shaderFactory.getTexLambert(), tEB408);
    eb408Obj->setTexture(sceneTextures[3]);
    scene7->addObject(eb408Obj);

    CompositeTransformation* tDoor = new CompositeTransformation();
    tDoor->addTransformation(tEB408);
    tDoor->addTransformation(new Translate(-2.43f, 0.0f, 7.55f));
    DrawableObject* doorObj = new DrawableObject(rm.getModel(20), shaderFactory.getTexPhong(), tDoor);
    doorObj->setTexture(sceneTextures[4]);
    scene7->addObject(doorObj);

    CompositeTransformation* tWhiteboard = new CompositeTransformation();
    tWhiteboard->addTransformation(tEB408);
    tWhiteboard->addTransformation(new Translate(-3.81f, -0.1f, 3.5f));
    DrawableObject* whiteboardObj = new DrawableObject(rm.getModel(21), shaderFactory.getTexPhong(), tWhiteboard);
    whiteboardObj->setTexture(sceneTextures[6]);
    scene7->addObject(whiteboardObj);

    CompositeTransformation* tChandelier = new CompositeTransformation();
    tChandelier->addTransformation(new Translate(0.0f, 1.58f, -2.0f));
    tChandelier->addTransformation(new Scale(0.8f));
    DrawableObject* chandelierObj = new DrawableObject(rm.getModel(22), shaderFactory.getTexPhong(), tChandelier);
    chandelierObj->setTexture(sceneTextures[7]);
    scene7->addObject(chandelierObj);

    CompositeTransformation* tShrekClass = new CompositeTransformation();
    tShrekClass->addTransformation(new Translate(-1.0f, -1.0f, -1.0f));
    tShrekClass->addTransformation(new Rotate(glm::radians(180.0f), 0.0f, 1.0f, 0.0f));
    DrawableObject* shrekClassObj = new DrawableObject(rm.getModel(15), shaderFactory.getTexPhong(), tShrekClass);
    shrekClassObj->setTexture(sceneTextures[0]);
    scene7->addObject(shrekClassObj);

    CompositeTransformation* tTableShrek = new CompositeTransformation();
    tTableShrek->addTransformation(new Translate(-1.0f, -0.1425f, -2.2f));
    tTableShrek->addTransformation(new Rotate(glm::radians(90.0f), 0.0f, 1.0f, 0.0f));
    tTableShrek->addTransformation(new Scale(0.25f));
    DrawableObject* tableShrekObj = new DrawableObject(rm.getModel(23), shaderFactory.getTexPhong(), tTableShrek);
    tableShrekObj->setTexture(sceneTextures[8]);
    scene7->addObject(tableShrekObj);

    CompositeTransformation* tFionaClass = new CompositeTransformation();
    tFionaClass->addTransformation(new Translate(1.0f, -1.0f, -1.0f));
    tFionaClass->addTransformation(new Rotate(glm::radians(180.0f), 0.0f, 1.0f, 0.0f));
    DrawableObject* fionaClassObj = new DrawableObject(rm.getModel(16), shaderFactory.getTexPhong(), tFionaClass);
    fionaClassObj->setTexture(sceneTextures[1]);
    scene7->addObject(fionaClassObj);

    CompositeTransformation* tTableFiona = new CompositeTransformation();
    tTableFiona->addTransformation(new Translate(1.0f, -0.1425f, -2.2f));
    tTableFiona->addTransformation(new Rotate(glm::radians(90.0f), 0.0f, 1.0f, 0.0f));
    tTableFiona->addTransformation(new Scale(0.25f));
    DrawableObject* tableFionaObj = new DrawableObject(rm.getModel(23), shaderFactory.getTexPhong(), tTableFiona);
    tableFionaObj->setTexture(sceneTextures[8]);
    scene7->addObject(tableFionaObj);

    CompositeTransformation* tSkybox7 = new CompositeTransformation();
    DrawableObject* skyboxObj7 = new DrawableObject(rm.getModel(18), shaderFactory.getSkybox(), tSkybox7);
    skyboxObj7->setTexture(sceneTextures[5]);
    scene7->setSkybox(skyboxObj7);

    scene7->addObject(new DrawableObject(rm.getModel(0), shaderFactory.getUI(), tLoginHUD));

    return scene7;
}

Scene* SceneFactory::createScene8(ResourceManager& rm, ShaderFactory& shaderFactory, const std::vector<Texture*>& sceneTextures, CompositeTransformation* tLoginHUD)
{
    Scene* scene8 = new Scene();

    CompositeTransformation* tTeren = new CompositeTransformation();
    tTeren->addTransformation(new Translate(0.0f, -1.0f, 0.0f));
    tTeren->addTransformation(new Scale(0.4f));
    DrawableObject* terenObj = new DrawableObject(rm.getModel(24), shaderFactory.getTexAmbient(), tTeren);
    terenObj->getMaterial().ambientStrength = 0.5f;
    terenObj->getMaterial().uvScale = 10.0f;
    terenObj->setTexture(sceneTextures[9]);
    scene8->addObject(terenObj);

    std::vector<glm::mat4> treeTerenMatrices;
    treeTerenMatrices.reserve(30);
    for (int i = 0; i < 30; i++)
    {
        float x = -10.0f + static_cast<float>(rand()) / RAND_MAX * 20.0f;
        float z = -10.0f + static_cast<float>(rand()) / RAND_MAX * 20.0f;
        float scale = 0.05f + static_cast<float>(rand()) / RAND_MAX * 0.08f;
        float rotAngle = static_cast<float>(rand()) / RAND_MAX * 360.0f;

        glm::mat4 m(1.0f);
        m = glm::translate(m, glm::vec3(x, -1.0f, z));
        m = glm::rotate(m, glm::radians(rotAngle), glm::vec3(0.0f, 1.0f, 0.0f));
        m = glm::scale(m, glm::vec3(scale));
        treeTerenMatrices.push_back(m);
    }
    scene8->addInstancedObject(rm.getModel(7), shaderFactory.getTreeInstanced(), treeTerenMatrices);

    std::vector<glm::mat4> bushTerenMatrices;
    bushTerenMatrices.reserve(20);
    for (int i = 0; i < 20; i++)
    {
        float x = -10.0f + static_cast<float>(rand()) / RAND_MAX * 20.0f;
        float z = -10.0f + static_cast<float>(rand()) / RAND_MAX * 20.0f;
        float scale = 0.08f + static_cast<float>(rand()) / RAND_MAX * 0.12f;
        float rotAngle = static_cast<float>(rand()) / RAND_MAX * 360.0f;

        glm::mat4 m(1.0f);
        m = glm::translate(m, glm::vec3(x, -1.0f, z));
        m = glm::rotate(m, glm::radians(rotAngle), glm::vec3(0.0f, 1.0f, 0.0f));
        m = glm::scale(m, glm::vec3(scale));
        bushTerenMatrices.push_back(m);
    }
    scene8->addInstancedObject(rm.getModel(8), shaderFactory.getAmbientInstanced(), bushTerenMatrices, nullptr, glm::vec3(0.08f, 0.45f, 0.08f), true, 0.8f, 0.0f);

    CompositeTransformation* tFionaForest = new CompositeTransformation();
    tFionaForest->addTransformation(new Translate(2.0f, -1.0f, -2.0f));
    tFionaForest->addTransformation(new Rotate(glm::radians(-45.0f), 0.0f, 1.0f, 0.0f));
    tFionaForest->addTransformation(new Scale(0.25f));
    DrawableObject* fionaForestObj = new DrawableObject(rm.getModel(16), shaderFactory.getTexAmbient(), tFionaForest);
    fionaForestObj->getMaterial().ambientStrength = 0.8f;
    fionaForestObj->setTexture(sceneTextures[1]);
    scene8->addObject(fionaForestObj);

    CompositeTransformation* tShrekForest = new CompositeTransformation();
    tShrekForest->addTransformation(new Translate(-2.0f, -1.0f, -2.0f));
    tShrekForest->addTransformation(new Rotate(glm::radians(45.0f), 0.0f, 1.0f, 0.0f));
    tShrekForest->addTransformation(new Scale(0.25f));
    DrawableObject* shrekForestObj = new DrawableObject(rm.getModel(15), shaderFactory.getTexAmbient(), tShrekForest);
    shrekForestObj->getMaterial().ambientStrength = 0.8f;
    shrekForestObj->setTexture(sceneTextures[0]);
    scene8->addObject(shrekForestObj);

    CompositeTransformation* tSkybox = new CompositeTransformation();
    DrawableObject* skyboxObj = new DrawableObject(rm.getModel(18), shaderFactory.getSkybox(), tSkybox);
    skyboxObj->setTexture(sceneTextures[5]);
    scene8->setSkybox(skyboxObj);

    scene8->addObject(new DrawableObject(rm.getModel(0), shaderFactory.getUI(), tLoginHUD));

    return scene8;
}

Scene* SceneFactory::createScene9(ResourceManager& rm, ShaderFactory& shaderFactory, const std::vector<Texture*>& sceneTextures, CompositeTransformation* tLoginHUD)
{
    Scene* scene9 = new Scene();

    CompositeTransformation* tTeren = new CompositeTransformation();
    tTeren->addTransformation(new Translate(0.0f, -1.0f, 0.0f));
    tTeren->addTransformation(new Scale(0.4f));
    DrawableObject* terenObj = new DrawableObject(rm.getModel(24), shaderFactory.getTexAmbient(), tTeren);
    terenObj->getMaterial().ambientStrength = 0.5f;
    terenObj->getMaterial().uvScale = 10.0f;
    terenObj->setTexture(sceneTextures[9]);
    scene9->addObject(terenObj);

    std::vector<glm::vec4> walls =
    {
        glm::vec4(-3.5f, -1.0f, -2.5f,  90.0f),
        glm::vec4(0.0f, -1.0f,  1.5f,  90.0f),
        glm::vec4(3.5f, -1.0f, -2.5f,  90.0f),
        glm::vec4(-1.8f, -1.0f, -5.0f,   0.0f),
        glm::vec4(1.8f, -1.0f, -5.0f,   0.0f),
        glm::vec4(-3.5f, -1.0f,  4.5f,   0.0f),
        glm::vec4(3.5f, -1.0f,  4.5f,   0.0f),
        glm::vec4(-13.5f, -1.0f, -7.5f,  90.0f),
        glm::vec4(-13.5f, -1.0f, -2.5f,  90.0f),
        glm::vec4(-13.5f, -1.0f,  2.5f,  90.0f),
        glm::vec4(-13.5f, -1.0f,  7.5f,  90.0f),
        glm::vec4(13.5f, -1.0f, -7.5f,  90.0f),
        glm::vec4(13.5f, -1.0f, -2.5f,  90.0f),
        glm::vec4(13.5f, -1.0f,  2.5f,  90.0f),
        glm::vec4(13.5f, -1.0f,  7.5f,  90.0f),
        glm::vec4(-8.0f, -1.0f, -11.5f,   0.0f),
        glm::vec4(-2.7f, -1.0f, -11.5f,   0.0f),
        glm::vec4(2.7f, -1.0f, -11.5f,   0.0f),
        glm::vec4(8.0f, -1.0f, -11.5f,   0.0f),
        glm::vec4(-8.0f, -1.0f,  11.5f,   0.0f),
        glm::vec4(-2.7f, -1.0f,  11.5f,   0.0f),
        glm::vec4(2.7f, -1.0f,  11.5f,   0.0f),
        glm::vec4(8.0f, -1.0f,  11.5f,   0.0f)
    };

    std::vector<glm::mat4> wallMatrices;
    wallMatrices.reserve(walls.size());
    for (const auto& w : walls)
    {
        glm::mat4 m(1.0f);
        m = glm::translate(m, glm::vec3(w.x, w.y, w.z));
        m = glm::rotate(m, glm::radians(w.w), glm::vec3(0.0f, 1.0f, 0.0f));
        m = glm::scale(m, glm::vec3(0.35f));
        wallMatrices.push_back(m);
    }
    scene9->addInstancedObject(rm.getModel(31), shaderFactory.getTexPhongMultiInstanced(), wallMatrices, sceneTextures[17], glm::vec3(1.0f), false, 0.5f, 0.1f);

    std::vector<glm::vec3> car1SplinePoints =
    {
        glm::vec3(-6.2f, -1.0f, -2.5f),
        glm::vec3(-3.5f, -1.0f,  1.2f),
        glm::vec3(-1.8f, -1.0f, -1.8f),
        glm::vec3(0.0f, -1.0f, -2.2f),
        glm::vec3(1.8f, -1.0f, -1.8f),
        glm::vec3(3.5f, -1.0f,  1.2f),
        glm::vec3(6.2f, -1.0f, -2.5f)
    };

    DynamicBezier* car1Bezier = new DynamicBezier(car1SplinePoints, 0.30f);

    for (int i = 0; i < car1Bezier->getPointCount(); i++)
    {
        BezierControlPoint* cp = new BezierControlPoint(car1Bezier, i);

        CompositeTransformation* tCtrlPoint = new CompositeTransformation();
        tCtrlPoint->addTransformation(cp);
        tCtrlPoint->addTransformation(new Translate(0.0f, 0.25f, 0.0f));
        tCtrlPoint->addTransformation(new Scale(0.09f));
        DrawableObject* ctrlPointObj = new DrawableObject(rm.getModel(2), shaderFactory.getAmbient(), tCtrlPoint, glm::vec3(1.0f, 0.2f, 0.2f));
        ctrlPointObj->getMaterial().ambientStrength = 1.0f;
        scene9->addObject(ctrlPointObj);
        scene9->addBezierPoint(ctrlPointObj->getID(), cp);
    }

    CompositeTransformation* tCar1 = new CompositeTransformation();
    tCar1->addTransformation(car1Bezier);
    tCar1->addTransformation(new Scale(0.35f));
    DrawableObject* car1Obj = new DrawableObject(rm.getModel(32), shaderFactory.getTexAmbient(), tCar1);
    car1Obj->getMaterial().ambientStrength = 0.85f;
    car1Obj->setTexture(sceneTextures[18]);
    scene9->addObject(car1Obj);

    std::vector<glm::vec3> car2SplinePoints =
    {
        glm::vec3(-9.8f, -1.0f,  8.5f),
        glm::vec3(-10.5f, -1.0f, -8.5f),
        glm::vec3(0.0f, -1.0f, -9.2f),
        glm::vec3(10.5f, -1.0f, -8.5f),
        glm::vec3(10.2f, -1.0f,  8.5f),
        glm::vec3(0.0f, -1.0f,  9.0f),
        glm::vec3(-8.8f, -1.0f,  8.5f)
    };

    DynamicBezier* car2Bezier = new DynamicBezier(car2SplinePoints, 0.22f);

    for (int i = 0; i < car2Bezier->getPointCount(); i++)
    {
        BezierControlPoint* cp = new BezierControlPoint(car2Bezier, i);

        CompositeTransformation* tCtrlPoint = new CompositeTransformation();
        tCtrlPoint->addTransformation(cp);
        tCtrlPoint->addTransformation(new Translate(0.0f, 0.25f, 0.0f));
        tCtrlPoint->addTransformation(new Scale(0.09f));
        DrawableObject* ctrlPointObj = new DrawableObject(rm.getModel(2), shaderFactory.getAmbient(), tCtrlPoint, glm::vec3(0.2f, 0.6f, 1.0f));
        ctrlPointObj->getMaterial().ambientStrength = 1.0f;
        scene9->addObject(ctrlPointObj);
        scene9->addBezierPoint(ctrlPointObj->getID(), cp);
    }

    CompositeTransformation* tCar2 = new CompositeTransformation();
    tCar2->addTransformation(car2Bezier);
    tCar2->addTransformation(new Scale(0.35f));
    DrawableObject* car2Obj = new DrawableObject(rm.getModel(32), shaderFactory.getTexAmbient(), tCar2);
    car2Obj->getMaterial().ambientStrength = 0.85f;
    car2Obj->setTexture(sceneTextures[18]);
    scene9->addObject(car2Obj);

    CompositeTransformation* tSkybox = new CompositeTransformation();
    DrawableObject* skyboxObj = new DrawableObject(rm.getModel(18), shaderFactory.getSkybox(), tSkybox);
    skyboxObj->setTexture(sceneTextures[5]);
    scene9->setSkybox(skyboxObj);

    scene9->addObject(new DrawableObject(rm.getModel(0), shaderFactory.getUI(), tLoginHUD));

    return scene9;
}