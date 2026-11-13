#pragma once

#include <vector>
#include "DrawableObject.h"
#include <glm/glm.hpp>

class Scene
{
private:
    std::vector<DrawableObject*> objects;
    DrawableObject* skybox = nullptr;

    int allocateId() const;

public:
    Scene();
    ~Scene();

    void addObject(DrawableObject* obj);
    void removeObject(int index);
    void removeObjectByID(int id);
    int findIndexByID(int id) const;

    std::vector<DrawableObject*>& getObjects() { return objects; }

    void plantObject(glm::vec3 pos, int sourceId, glm::vec3 cameraPos);
    void plantMovingObject(glm::vec3 pA, glm::vec3 pB, int sourceId);

    void setSkybox(DrawableObject* sb);
    void draw() const;
};