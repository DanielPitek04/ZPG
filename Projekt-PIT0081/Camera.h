#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Subject.h"

class Camera : public Subject
{
private:
    glm::vec3 eye;
    glm::vec3 target;
    glm::vec3 up;

    float alpha;
    float fi;

    glm::mat4 viewMatrix;
    glm::mat4 projectMatrix;

    void updateTarget();

public:
    Camera();

    void recalcViewMatrix();
    void recalcProjectMatrix(float width, float height);
    void updateAspectRatio(int width, int height);

    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix() const;
    glm::vec3 getPosition() const;
    glm::vec3 getTarget() const;

    void moveForward(float distance);
    void moveBackward(float distance);
    void moveLeft(float distance);
    void moveRight(float distance);
    void addAngles(float deltaAlpha, float deltaFi);
};