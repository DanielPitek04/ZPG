#include "LightFactory.h"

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

void LightFactory::createForestLight(Light* forestLight, ShaderProgram* spTree, ShaderProgram* spClock, ShaderProgram* spForestLambert)
{
    forestLight->setPosition(glm::vec3(0.0f, -0.2f, 0.0f));
    forestLight->setColor(glm::vec3(1.0f, 0.85f, 0.3f));
    forestLight->setAttenuation(1.0f, 1.2f, 2.5f);

    forestLight->addObserver(spTree);
    forestLight->addObserver(spClock);
    forestLight->addObserver(spForestLambert);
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