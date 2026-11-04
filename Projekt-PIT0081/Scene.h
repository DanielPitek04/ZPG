#pragma once

#include <vector>
#include "DrawableObject.h"

class Scene 
{
private:
    std::vector<DrawableObject*> objects;
    DrawableObject* skybox = nullptr;

public:
    Scene();
    ~Scene();

    void addObject(DrawableObject* obj);
    void setSkybox(DrawableObject* sb);
    void draw() const;
};