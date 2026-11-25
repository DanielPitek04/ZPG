#include "Scene.h"
#include "Translate.h"
#include "Rotate.h"
#include "Scale.h"
#include "ParametricMove.h"
#include "CompositeTransformation.h"
#include "ShaderProgram.h"
#include <cstdio>

Scene::Scene()
{
    initLightUBO();
}

Scene::~Scene()
{
    for (auto obj : objects)
    {
        delete obj;
    }
    objects.clear();

    for (auto light : lights)
    {
        delete light;
    }
    lights.clear();
    attachedLights.clear();
    bezierPoints.clear();

    delete skybox;
    skybox = nullptr;

    if (lightUBO != 0)
    {
        glDeleteBuffers(1, &lightUBO);
        lightUBO = 0;
    }
}

void Scene::initLightUBO()
{
    glGenBuffers(1, &lightUBO);
    glBindBuffer(GL_UNIFORM_BUFFER, lightUBO);
    glBufferData(GL_UNIFORM_BUFFER, sizeof(GPULightData) * MAX_LIGHTS, nullptr, GL_DYNAMIC_DRAW);
    glBindBufferBase(GL_UNIFORM_BUFFER, 0, lightUBO);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

void Scene::updateLightsUBO() const
{
    if (lightUBO == 0)
    {
        return;
    }

    glBindBufferBase(GL_UNIFORM_BUFFER, 0, lightUBO);

    std::vector<GPULightData> gpuLights;
    size_t count = lights.size();
    if (count > MAX_LIGHTS)
    {
        count = MAX_LIGHTS;
    }
    gpuLights.reserve(count);

    for (size_t i = 0; i < count; ++i)
    {
        Light* l = lights[i];
        GPULightData data;
        data.position = glm::vec4(l->getPosition(), static_cast<float>(l->getType()));
        data.direction = glm::vec4(l->getDirection(), l->isEnabled() ? 1.0f : 0.0f);
        data.color = glm::vec4(l->getColor(), l->getCutOff());
        data.attenuation = glm::vec4(l->getAttenuation(), l->getOuterCutOff());
        gpuLights.push_back(data);
    }

    if (!gpuLights.empty())
    {
        glBindBuffer(GL_UNIFORM_BUFFER, lightUBO);
        glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(GPULightData) * gpuLights.size(), gpuLights.data());
        glBindBuffer(GL_UNIFORM_BUFFER, 0);
    }
}

void Scene::addLight(Light* light)
{
    if (light != nullptr)
    {
        lights.push_back(light);
    }
}

void Scene::attachLightToObject(DrawableObject* obj, Light* light)
{
    if (obj != nullptr && light != nullptr)
    {
        attachedLights.push_back({ obj, light });
    }
}

const std::vector<Light*>& Scene::getLights() const
{
    return lights;
}

void Scene::addBezierPoint(int objectId, BezierControlPoint* cp)
{
    if (cp != nullptr)
    {
        bezierPoints.push_back({ objectId, cp });
    }
}

void Scene::moveBezierPoint(int objectId, const glm::vec3& newPos)
{
    for (size_t i = 0; i < bezierPoints.size(); ++i)
    {
        if (bezierPoints[i].first == objectId)
        {
            bezierPoints[i].second->moveTo(newPos);
            printf("[BEZIER] Moved point to [%.2f, %.2f, %.2f]\n", newPos.x, newPos.y, newPos.z);
            return;
        }
    }
}

int Scene::allocateId() const
{
    std::vector<bool> used(256, false);
    for (auto obj : objects)
    {
        int id = obj->getID();
        if (id > 0 && id < 256)
        {
            used[id] = true;
        }
    }

    for (int id = 1; id < 256; ++id)
    {
        if (!used[id])
        {
            return id;
        }
    }
    return 0;
}

std::vector<DrawableObject*>& Scene::getObjects()
{
    return objects;
}

void Scene::addObject(DrawableObject* obj)
{
    if (obj != nullptr)
    {
        obj->setID(allocateId());
        objects.push_back(obj);
    }
}

void Scene::removeObject(int index)
{
    if (index >= 0 && index < static_cast<int>(objects.size()))
    {
        delete objects[index];
        objects.erase(objects.begin() + index);
    }
}

void Scene::removeObjectByID(int id)
{
    removeObject(findIndexByID(id));
}

int Scene::findIndexByID(int id) const
{
    if (id <= 0)
    {
        return -1;
    }

    for (size_t i = 0; i < objects.size(); ++i)
    {
        if (objects[i]->getID() == id)
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void Scene::plantObject(glm::vec3 pos, int sourceId, glm::vec3 cameraPos)
{
    int sourceIndex = findIndexByID(sourceId);
    if (sourceIndex < 0)
    {
        printf("Nothing selected - click an object first\n");
        return;
    }

    DrawableObject* source = objects[sourceIndex];

    glm::vec3 scaleOfObject(0.08f, 0.08f, 0.08f);
    if (source->getTransformation() != nullptr)
    {
        glm::mat4 originalScale = source->getTransformation()->getMatrix();
        scaleOfObject.x = glm::length(glm::vec3(originalScale[0]));
        scaleOfObject.y = glm::length(glm::vec3(originalScale[1]));
        scaleOfObject.z = glm::length(glm::vec3(originalScale[2]));
    }

    glm::vec3 lookDir = cameraPos - pos;
    float angle = atan2(lookDir.x, lookDir.z);

    CompositeTransformation* newTransform = new CompositeTransformation();
    newTransform->addTransformation(new Translate(pos.x, pos.y, pos.z));
    newTransform->addTransformation(new Rotate(angle, 0.0f, 1.0f, 0.0f));
    newTransform->addTransformation(new Scale(scaleOfObject.x, scaleOfObject.y, scaleOfObject.z));

    DrawableObject* newObj = new DrawableObject(source->getModel(), source->getShaderProgram(), newTransform);
    newObj->setMaterial(source->getMaterial());

    if (source->getTexture() != nullptr)
    {
        newObj->setTexture(source->getTexture());
    }

    addObject(newObj);
    printf("Planted object ID: %d at [%.2f, %.2f, %.2f]\n", newObj->getID(), pos.x, pos.y, pos.z);
}

void Scene::plantMovingObject(glm::vec3 pA, glm::vec3 pB, int sourceId)
{
    int sourceIndex = findIndexByID(sourceId);
    if (sourceIndex < 0)
    {
        printf("Nothing selected - click an object first\n");
        return;
    }

    DrawableObject* source = objects[sourceIndex];

    glm::vec3 scaleOfObject(0.08f, 0.08f, 0.08f);
    if (source->getTransformation() != nullptr)
    {
        glm::mat4 originalScale = source->getTransformation()->getMatrix();
        scaleOfObject.x = glm::length(glm::vec3(originalScale[0]));
        scaleOfObject.y = glm::length(glm::vec3(originalScale[1]));
        scaleOfObject.z = glm::length(glm::vec3(originalScale[2]));
    }

    CompositeTransformation* newTransform = new CompositeTransformation();
    newTransform->addTransformation(new ParametricMove(pA, pB, 0.5f));
    newTransform->addTransformation(new Scale(scaleOfObject.x, scaleOfObject.y, scaleOfObject.z));

    DrawableObject* newObj = new DrawableObject(source->getModel(), source->getShaderProgram(), newTransform);
    newObj->setMaterial(source->getMaterial());

    if (source->getTexture() != nullptr)
    {
        newObj->setTexture(source->getTexture());
    }

    addObject(newObj);
    printf("Created moving object ID: %d between points A and B\n", newObj->getID());
}

void Scene::setSkybox(DrawableObject* sb)
{
    if (skybox != sb)
    {
        delete skybox;
        skybox = sb;
    }
}

void Scene::draw() const
{
    for (size_t i = 0; i < attachedLights.size(); ++i)
    {
        DrawableObject* obj = attachedLights[i].first;
        Light* light = attachedLights[i].second;
        if (obj != nullptr && light != nullptr && obj->getTransformation() != nullptr)
        {
            glm::mat4 modelMatrix = obj->getTransformation()->getMatrix();
            glm::vec3 currentPos = glm::vec3(modelMatrix[3]);
            light->setPosition(currentPos);
        }
    }

    updateLightsUBO();

    int activeLights = static_cast<int>(lights.size());
    if (activeLights > MAX_LIGHTS)
    {
        activeLights = MAX_LIGHTS;
    }

    if (skybox != nullptr)
    {
        glDepthFunc(GL_LEQUAL);
        glDepthMask(GL_FALSE);

        skybox->draw();

        glDepthMask(GL_TRUE);
        glDepthFunc(GL_LESS);
    }

    glEnable(GL_STENCIL_TEST);
    glStencilMask(0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

    for (size_t i = 0; i < objects.size(); ++i)
    {
        ShaderProgram* shader = objects[i]->getShaderProgram();
        if (shader != nullptr)
        {
            shader->useProgram();
            shader->setUniform("numberOfLights", activeLights);
        }

        glStencilFunc(GL_ALWAYS, objects[i]->getID(), 0xFF);
        objects[i]->draw();
    }

    glDisable(GL_STENCIL_TEST);
}