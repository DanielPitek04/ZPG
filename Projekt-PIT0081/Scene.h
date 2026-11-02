#pragma once

#include <vector>
#include "DrawableObject.h"

class Scene 
{
private:
    std::vector<DrawableObject*> objects;

public:
    Scene();
    ~Scene();

    void addObject(DrawableObject* obj);
    void draw() const;
};