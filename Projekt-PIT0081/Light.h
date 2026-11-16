#pragma once

#include <glm/glm.hpp>
#include "Subject.h"
#include "Observer.h"
#include "Camera.h"

enum class LightType
{
    POINT = 0,
    DIRECTIONAL = 1,
    SPOTLIGHT = 2
};

class Light : public Subject, public Observer
{
private:
    LightType type;
    glm::vec3 position;
    glm::vec3 direction;
    glm::vec3 color;
    glm::vec3 attenuation;

    float cutOff;
    float outerCutOff;
    bool enabled;

    Camera* attachedCamera = nullptr;

public:
    Light(LightType type = LightType::POINT,
        const glm::vec3& position = glm::vec3(0.0f),
        const glm::vec3& color = glm::vec3(1.0f),
        const glm::vec3& attenuation = glm::vec3(1.0f, 0.09f, 0.032f));

    void attachToCamera(Camera* camera);
    void notifySubject(const Subject* subject) override;
    void toggle();

    LightType getType() const;
    const glm::vec3& getPosition() const;
    const glm::vec3& getDirection() const;
    const glm::vec3& getColor() const;
    const glm::vec3& getAttenuation() const;
    float getCutOff() const;
    float getOuterCutOff() const;
    bool isEnabled() const;

    void setType(LightType newType);
    void setPosition(const glm::vec3& newPosition);
    void setDirection(const glm::vec3& newDirection);
    void setColor(const glm::vec3& newColor);
    void setAttenuation(float constant, float linear, float quadratic);
    void setSpotAngles(float innerDegrees, float outerDegrees);
    void setEnabled(bool state);
};