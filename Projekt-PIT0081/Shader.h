#ifndef SHADER_H
#define SHADER_H

#include <glad/gl.h>
#include <string>

class Shader 
{
private:
    GLuint shaderID;
    GLuint createShaderFromFile(GLenum shaderType, const char* shaderFile);

public:
    Shader(GLenum shaderType, const char* filePath);
    ~Shader();

    GLuint getID() const;
};

#endif