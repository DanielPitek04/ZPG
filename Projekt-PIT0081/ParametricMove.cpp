#include "ParametricMove.h"
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath> 

ParametricMove::ParametricMove(glm::vec3 a, glm::vec3 b, float moveSpeed)
    : pointA(a), pointB(b), speed(moveSpeed), t(0.0f), direction(1)
{
    lastTime = static_cast<float>(glfwGetTime());
}

glm::mat4 ParametricMove::getMatrix() const
{
    float currentTime = static_cast<float>(glfwGetTime());
    float deltaTime = currentTime - lastTime;
    lastTime = currentTime; 

    t += direction * speed * deltaTime;

    if (t >= 1.0f)
    {
        t = 1.0f;
        direction = -1;
    }
    else if (t <= 0.0f)
    {
        t = 0.0f;
        direction = 1;
    }

    glm::vec3 currentPos = pointA + (pointB - pointA) * t;
    glm::mat4 translation = glm::translate(glm::mat4(1.0f), currentPos);

    glm::vec3 moveDir = pointB - pointA;
    if (direction == -1)
    {
        moveDir = -moveDir;
    }

    float angle = atan2(moveDir.x, moveDir.z);
    glm::mat4 rotation = glm::rotate(glm::mat4(1.0f), angle, glm::vec3(0.0f, 1.0f, 0.0f));

    return translation * rotation;
}