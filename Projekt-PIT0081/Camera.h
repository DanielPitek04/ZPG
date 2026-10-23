#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>

class Observer;

class Camera
{
private:
    glm::vec3 eye;
    glm::vec3 target;
    glm::vec3 up;

    float alpha;
    float fi;

    glm::mat4 viewMatrix;
    glm::mat4 projectMatrix;

    std::vector<Observer*> observers;

    void updateTarget();
    void recalcViewMatrix();
    void recalcProjectMatrix(float width, float height);

public:
    Camera();

    void updateAspectRatio(int width, int height);

    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix() const;
    glm::vec3 getPosition() const;

    void addAngles(float deltaAlpha, float deltaFi);

    void moveForward(float distance = 0.1f);
    void moveBackward(float distance = 0.1f);
    void moveRight(float distance = 0.1f);
    void moveLeft(float distance = 0.1f);

    void addObserver(Observer* observer);
    void removeObserver(Observer* observer);
    void notifyObservers() const;
};

#endif