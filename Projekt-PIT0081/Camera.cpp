#include "Camera.h"
#include "Observer.h"
#include <cmath>
#include <algorithm>
#include <glm/gtc/constants.hpp>

Camera::Camera() : eye(0.0f, 0.0f, 1.5f), target(0.0f, 0.0f, -1.0f), up(0.0f, 1.0f, 0.0f), alpha(glm::radians(90.0f)), fi(glm::radians(-90.0f))
{
    updateTarget();
    recalcProjectMatrix(800.0f, 600.0f);
    recalcViewMatrix();
}

void Camera::updateTarget()
{
    target.x = std::sin(alpha) * std::cos(fi);
    target.z = std::sin(alpha) * std::sin(fi);
    target.y = std::cos(alpha);
    target = glm::normalize(target);
}

void Camera::recalcViewMatrix()
{
    viewMatrix = glm::lookAt(eye, eye + target, up);
    notifyObservers();
}

void Camera::recalcProjectMatrix(float width, float height)
{
    if (width == 0 || height == 0)
    {
        return;
    }
    projectMatrix = glm::perspective(glm::radians(60.0f), width / height, 0.1f, 100.0f);
    notifyObservers();
}

void Camera::updateAspectRatio(int width, int height)
{
    recalcProjectMatrix(static_cast<float>(width), static_cast<float>(height));
}

glm::mat4 Camera::getViewMatrix() const
{
    return viewMatrix;
}

glm::mat4 Camera::getProjectionMatrix() const
{
    return projectMatrix;
}

glm::vec3 Camera::getPosition() const
{
    return eye;
}

void Camera::moveForward(float distance)
{
    eye += distance * glm::normalize(target);
    recalcViewMatrix();
}

void Camera::moveBackward(float distance)
{
    eye -= distance * glm::normalize(target);
    recalcViewMatrix();
}

void Camera::moveLeft(float distance)
{
    eye -= distance * glm::normalize(glm::cross(target, up));
    recalcViewMatrix();
}

void Camera::moveRight(float distance)
{
    eye += distance * glm::normalize(glm::cross(target, up));
    recalcViewMatrix();
}

void Camera::addAngles(float deltaAlpha, float deltaFi)
{
    alpha += deltaAlpha;
    fi += deltaFi;

    alpha = glm::clamp(alpha, glm::radians(1.0f), glm::pi<float>() - glm::radians(1.0f));
    fi = std::fmod(fi, glm::two_pi<float>());

    updateTarget();
    recalcViewMatrix();
}

void Camera::addObserver(Observer* observer)
{
    observers.push_back(observer);
    observer->updateCamera(this);
}

void Camera::removeObserver(Observer* observer)
{
    observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
}

void Camera::notifyObservers() const
{
    for (Observer* observer : observers)
    {
        observer->updateCamera(this);
    }
}