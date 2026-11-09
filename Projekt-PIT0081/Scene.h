#pragma once

#include <vector>
#include <glm/glm.hpp>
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
    void removeObject(int index);
    void plantObject(glm::vec3 pos, int selectedIndex = -1);
    void setSkybox(DrawableObject* sb);
    void draw() const;
};