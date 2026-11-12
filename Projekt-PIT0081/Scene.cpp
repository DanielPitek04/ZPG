#include "Scene.h"
#include "Translate.h"
#include "Scale.h"
#include "ParametricMove.h"
#include "CompositeTransformation.h"
#include <cstdio>

Scene::Scene() {}

Scene::~Scene()
{
    for (auto obj : objects)
    {
        delete obj;
    }
    objects.clear();

    delete skybox;
    skybox = nullptr;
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

void Scene::plantObject(glm::vec3 pos, int sourceId)
{
    int sourceIndex = findIndexByID(sourceId);
    if (sourceIndex < 0)
    {
        printf("Nothing selected - click an object first\n");
        return;
    }

    DrawableObject* source = objects[sourceIndex];

    CompositeTransformation* newTransform = new CompositeTransformation();
    newTransform->addTransformation(new Translate(pos.x, pos.y, pos.z));
    newTransform->addTransformation(new Scale(0.08f));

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

    CompositeTransformation* newTransform = new CompositeTransformation();
    newTransform->addTransformation(new ParametricMove(pA, pB, 0.5f));
    newTransform->addTransformation(new Scale(0.08f));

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
        glStencilFunc(GL_ALWAYS, objects[i]->getID(), 0xFF);
        objects[i]->draw();
    }

    glDisable(GL_STENCIL_TEST);
}