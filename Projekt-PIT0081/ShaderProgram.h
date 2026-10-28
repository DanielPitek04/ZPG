#ifndef SHADER_PROGRAM_H
#define SHADER_PROGRAM_H

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Shader.h"
#include "Observer.h"
#include "LightObserver.h"

class ShaderProgram : public Observer, public LightObserver
{
private:
    GLuint id;

public:
    ShaderProgram(Shader* vertexShader, Shader* fragmentShader);
    ~ShaderProgram() override;

    void useProgram() const;
    static void unuseProgram();

    void setUniform(const char* name, const glm::mat4& matrix) const;
    void setUniform(const char* name, const glm::mat3& matrix) const; 
    void setUniform(const char* name, const glm::vec3& vec) const;
    void setUniform(const char* name, float val) const;
    void setUniform(const char* name, int val) const;

    void updateCamera(const Camera* camera) override;
    void updateLight(const Light* light) override;
};

#endif