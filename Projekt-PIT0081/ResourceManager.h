#pragma once

#include <vector>
#include "Model.h"

class ResourceManager 
{
private:
    std::vector<Model*> models;

public:
    ResourceManager() = default;
    ~ResourceManager();

    void addModel(Model* model);
    Model* getModel(int index);

    void clear();
};