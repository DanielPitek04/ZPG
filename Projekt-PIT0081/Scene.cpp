#include "Scene.h"

Scene::Scene() {}

Scene::~Scene()
{
    for (auto obj : objects)
    {
        delete obj;
    }
    objects.clear();
}

void Scene::addObject(DrawableObject* obj)
{
    objects.push_back(obj);
}

void Scene::setSkybox(DrawableObject* sb)
{
    skybox = sb;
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

    for (auto obj : objects)
    {
        obj->draw();
    }
}