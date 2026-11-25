#pragma once

#include <vector>
#include <utility>
#include <glad/gl.h>
#include <glm/glm.hpp>
#include "DrawableObject.h"
#include "Light.h"
#include "BezierControlPoint.h"

#define MAX_LIGHTS 10

struct GPULightData
{
    glm::vec4 position;
    glm::vec4 direction;
    glm::vec4 color;
    glm::vec4 attenuation;
};

class Scene
{
private:
    std::vector<DrawableObject*> objects;
    std::vector<Light*> lights;
    std::vector<std::pair<DrawableObject*, Light*>> attachedLights;
    std::vector<std::pair<int, BezierControlPoint*>> bezierPoints;
    DrawableObject* skybox = nullptr;

    GLuint lightUBO = 0;

    int allocateId() const;
    void initLightUBO();
    void updateLightsUBO() const;

public:
    Scene();
    ~Scene();

    void addObject(DrawableObject* obj);
    void removeObject(int index);
    void removeObjectByID(int id);
    int findIndexByID(int id) const;

    void addLight(Light* light);
    void attachLightToObject(DrawableObject* obj, Light* light);
    const std::vector<Light*>& getLights() const;

    void addBezierPoint(int objectId, BezierControlPoint* cp);
    void moveBezierPoint(int objectId, const glm::vec3& newPos);

    std::vector<DrawableObject*>& getObjects();

    void plantObject(glm::vec3 pos, int sourceId, glm::vec3 cameraPos);
    void plantMovingObject(glm::vec3 pA, glm::vec3 pB, int sourceId);

    void setSkybox(DrawableObject* sb);
    void draw() const;
};