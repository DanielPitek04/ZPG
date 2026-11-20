#include "LightFactory.h"
#include "DynamicTranslate.h"
#include "Scale.h"
#include "Translate.h"
#include "CompositeTransformation.h"
#include "DrawableObject.h"
#include <cstdlib>

void LightFactory::createMainLight(Light* light, ShaderProgram* spAmbient, ShaderProgram* spLambert, ShaderProgram* spPhong, ShaderProgram* spBlinn)
{
    light->setPosition(glm::vec3(0.0f, 0.0f, 0.0f));
    light->setColor(glm::vec3(1.0f, 1.0f, 1.0f));
    light->setAttenuation(1.0f, 0.09f, 0.032f);

    light->addObserver(spAmbient);
    light->addObserver(spLambert);
    light->addObserver(spPhong);
    light->addObserver(spBlinn);
}

void LightFactory::createFireflies(Scene* scene, Model* mFirefly, ShaderProgram* spFirefly, int count, Texture* fireflyTex)
{
    for (int i = 0; i < count; i++)
    {
        float x = -4.5f + static_cast<float>(rand()) / RAND_MAX * 9.0f;
        float y = -0.3f + static_cast<float>(rand()) / RAND_MAX * 0.55f;
        float z = -4.5f + static_cast<float>(rand()) / RAND_MAX * 9.0f;
        glm::vec3 startPos(x, y, z);

        CompositeTransformation* tFirefly = new CompositeTransformation();
        tFirefly->addTransformation(new DynamicTranslate(startPos, 0.45f));
        tFirefly->addTransformation(new Scale(0.65f)); 
        DrawableObject* fireflyObj = new DrawableObject(mFirefly, spFirefly, tFirefly, glm::vec3(1.0f, 1.0f, 0.3f));
        fireflyObj->getMaterial().ambientStrength = 1.0f;
        fireflyObj->setTexture(fireflyTex);
        scene->addObject(fireflyObj);

        Light* fireflyLight = new Light(LightType::POINT, startPos, glm::vec3(1.0f, 0.9f, 0.35f), glm::vec3(1.0f, 0.7f, 1.8f));
        scene->addLight(fireflyLight);
        scene->attachLightToObject(fireflyObj, fireflyLight);
    }
}

void LightFactory::createCrystalLights(Scene* scene, Model* mCrystal, ShaderProgram* spCrystal, int count, Texture* crystalTex)
{
    for (int i = 0; i < count; i++)
    {
        float x = -4.5f + static_cast<float>(rand()) / RAND_MAX * 9.0f;
        float y = -0.45f;
        float z = -4.5f + static_cast<float>(rand()) / RAND_MAX * 9.0f;
        glm::vec3 pos(x, y, z);

        CompositeTransformation* tCrystal = new CompositeTransformation();
        tCrystal->addTransformation(new Translate(pos.x, pos.y, pos.z));
        tCrystal->addTransformation(new Scale(0.18f));
        DrawableObject* crystalObj = new DrawableObject(mCrystal, spCrystal, tCrystal, glm::vec3(0.15f, 1.0f, 0.35f));
        crystalObj->getMaterial().ambientStrength = 1.0f;
        crystalObj->setTexture(crystalTex);
        scene->addObject(crystalObj);

        Light* crystalLight = new Light(LightType::POINT, pos + glm::vec3(0.0f, 0.15f, 0.0f), glm::vec3(0.15f, 1.0f, 0.35f), glm::vec3(1.0f, 0.35f, 0.9f));
        scene->addLight(crystalLight);
    }
}

Light* LightFactory::createFlashlight(Scene* scene, Camera* camera)
{
    Light* flashlight = new Light(LightType::SPOTLIGHT, camera->getPosition(), glm::vec3(1.0f, 0.98f, 0.9f), glm::vec3(1.0f, 0.045f, 0.0075f));
    flashlight->setSpotAngles(12.5f, 17.5f);
    flashlight->setEnabled(false);
    flashlight->attachToCamera(camera);
    scene->addLight(flashlight);

    return flashlight;
}

void LightFactory::createClassroomLight(Light* classroomLight, ShaderProgram* a, ShaderProgram* l, ShaderProgram* p, ShaderProgram* b)
{
    classroomLight->setPosition(glm::vec3(0.0f, 1.49f, -2.0f));
    classroomLight->setColor(glm::vec3(1.0f, 1.0f, 1.0f));
    classroomLight->setAttenuation(1.0f, 0.02f, 0.005f);

    classroomLight->addObserver(a);
    classroomLight->addObserver(l);
    classroomLight->addObserver(p);
    classroomLight->addObserver(b);
}