#ifndef SHADER_PROGRAM_H
#define SHADER_PROGRAM_H

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Shader.h"

class ShaderProgram
{
private:
    GLuint id;

public:
    ShaderProgram(Shader* vertexShader, Shader* fragmentShader);
    ~ShaderProgram();

    bool setShaderProgram();
    void useProgram() const;
    void setUniform(const char* name, const glm::mat4& matrix) const;
};

#endif