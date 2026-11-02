#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <string>

class Texture 
{
private:
    GLuint textureID;
    int width;
    int height;
    int channels;

public:
    Texture(const std::string& filePath);
    ~Texture();

    void bind(GLuint textureUnit = 0) const;
    void unbind() const;
};