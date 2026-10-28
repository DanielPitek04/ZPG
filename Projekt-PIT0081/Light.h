#ifndef LIGHT_H
#define LIGHT_H

#include <vector>
#include <glm/glm.hpp>

class LightObserver;

class Light
{
private:
    glm::vec3 position;
    glm::vec3 color;
    glm::vec3 attenuation;   

    std::vector<LightObserver*> observers;

public:
    Light(const glm::vec3& position = glm::vec3(0.0f),
        const glm::vec3& color = glm::vec3(1.0f),
        const glm::vec3& attenuation = glm::vec3(1.0f, 0.09f, 0.032f));

    const glm::vec3& getPosition() const;
    const glm::vec3& getColor() const;
    const glm::vec3& getAttenuation() const;

    void setPosition(const glm::vec3& newPosition);
    void setColor(const glm::vec3& newColor);
    void setAttenuation(float constant, float linear, float quadratic);

    void attach(LightObserver* observer);
    void detach(LightObserver* observer);
    void notifyObservers() const;
};

#endif