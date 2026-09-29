#ifndef SHADER_PROGRAM_H
#define SHADER_PROGRAM_H

#include <glad/gl.h>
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
    GLuint getID() const;

    void setUniform(const char* name, float value) const;
    void setUniform(const char* name, float x, float y, float z) const;
    void setUniform(const char* name, int value) const;
};

#endif