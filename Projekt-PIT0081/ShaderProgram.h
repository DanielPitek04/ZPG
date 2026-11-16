#pragma once

#include <glad/gl.h>
#include <glm/glm.hpp>
#include "Observer.h"

class Camera;
class Light;
class Subject;
class Shader;

class ShaderProgram : public Observer
{
private:
    GLuint id;

    void updateCamera(const Camera* camera);
    void updateLight(const Light* light);

public:
    ShaderProgram(Shader* vertexShader, Shader* fragmentShader);
    ~ShaderProgram() override;

    void useProgram() const;
    static void unuseProgram();

    void setUniform(const char* name, const glm::mat4& matrix) const;
    void setUniform(const char* name, const glm::mat3& matrix) const;
    void setUniform(const char* name, const glm::vec3& vec) const;
    void setUniform(const char* name, const glm::vec4& vec) const;
    void setUniform(const char* name, float val) const;
    void setUniform(const char* name, int val) const;

    void notifySubject(const Subject* subject) override;
};