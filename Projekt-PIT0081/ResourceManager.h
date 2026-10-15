#ifndef RESOURCE_MANAGER_H
#define RESOURCE_MANAGER_H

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

#endif