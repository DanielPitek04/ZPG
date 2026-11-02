#pragma once

#include <vector>
#include "Model.h"
#include "Texture.h"

class ResourceManager
{
private:
    std::vector<Model*> models;
    std::vector<Texture*> textures;

public:
    ~ResourceManager();

    void clear();

    void addModel(Model* model);
    Model* getModel(int index);

    void addTexture(Texture* texture);
};