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

    for (auto t : textures)
    {
        delete t;
    }
    textures.clear();
}

void ResourceManager::addModel(Model* model) 
{
    models.push_back(model);
}

Model* ResourceManager::getModel(int index) 
{
    return models[index];
}

void ResourceManager::addTexture(Texture* texture)
{
    textures.push_back(texture);
}