#include "Light.h"
#include <glm/trigonometric.hpp>

Light::Light(LightType type, const glm::vec3& position, const glm::vec3& color, const glm::vec3& attenuation)
    : type(type), position(position), direction(0.0f, -1.0f, 0.0f), color(color),
    attenuation(attenuation), cutOff(glm::cos(glm::radians(12.5f))),
    outerCutOff(glm::cos(glm::radians(17.5f))), enabled(true) {}

void Light::attachToCamera(Camera* camera)
{
    attachedCamera = camera;
    if (attachedCamera != nullptr)
    {
        attachedCamera->addObserver(this);
        notifySubject(attachedCamera);
    }
}

void Light::notifySubject(const Subject* subject)
{
    if (attachedCamera != nullptr && subject == attachedCamera)
    {
        position = attachedCamera->getPosition();
        direction = attachedCamera->getTarget();
    }
}

void Light::toggle()
{
    enabled = !enabled;
    notifyObservers();
}

LightType Light::getType() const
{
    return type;
}

const glm::vec3& Light::getPosition() const
{
    return position;
}

const glm::vec3& Light::getDirection() const
{
    return direction;
}

const glm::vec3& Light::getColor() const
{
    return color;
}

const glm::vec3& Light::getAttenuation() const
{
    return attenuation;
}

float Light::getCutOff() const
{
    return cutOff;
}

float Light::getOuterCutOff() const
{
    return outerCutOff;
}

bool Light::isEnabled() const
{
    return enabled;
}

void Light::setType(LightType newType)
{
    type = newType;
    notifyObservers();
}

void Light::setPosition(const glm::vec3& newPosition)
{
    position = newPosition;
    notifyObservers();
}

void Light::setDirection(const glm::vec3& newDirection)
{
    direction = newDirection;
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

void Light::setSpotAngles(float innerDegrees, float outerDegrees)
{
    cutOff = glm::cos(glm::radians(innerDegrees));
    outerCutOff = glm::cos(glm::radians(outerDegrees));
    notifyObservers();
}

void Light::setEnabled(bool state)
{
    enabled = state;
    notifyObservers();
}