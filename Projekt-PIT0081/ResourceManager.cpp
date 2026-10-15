#include "ResourceManager.h"
#include "Model.h"

ResourceManager::~ResourceManager()
{
    clear(); 
}

void ResourceManager::clear()
{
    for (Model* m : models)
    {
        delete m;
    }
    models.clear();
}

void ResourceManager::addModel(Model* model) 
{
    models.push_back(model);
}

Model* ResourceManager::getModel(int index) 
{
    return models[index];
}