#include "Light.h"
#include "Observer.h"
#include <algorithm>

Light::Light(const glm::vec3& position, const glm::vec3& color, const glm::vec3& attenuation)
    : position(position), color(color), attenuation(attenuation) {}

const glm::vec3& Light::getPosition() const
{
    return position;
}

const glm::vec3& Light::getColor() const
{
    return color;
}

const glm::vec3& Light::getAttenuation() const
{
    return attenuation;
}

void Light::setPosition(const glm::vec3& newPosition)
{
    position = newPosition;
    notifyObservers();
}

void Light::setColor(const glm::vec3& newColor)
{
    color = newColor;
    notifyObservers();
}

void Light::setAttenuation(float constant, float linear, float quadratic)
{
    attenuation = glm::vec3(constant, linear, quadratic);
    notifyObservers();
}

void Light::attach(Observer* observer)
{
    observers.push_back(observer);
    observer->updateLight(this);
}

void Light::detach(Observer* observer)
{
    observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
}

void Light::notifyObservers() const
{
    for (Observer* observer : observers)
    {
        observer->updateLight(this);
    }
}