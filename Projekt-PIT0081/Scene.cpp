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

void Scene::draw() const 
{
    for (auto obj : objects) 
    {
        obj->draw();
    }
}