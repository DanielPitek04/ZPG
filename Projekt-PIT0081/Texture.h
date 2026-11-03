#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <string>
#include <vector>

class Texture 
{
private:
    GLuint textureID;
    int width = 0;
    int height = 0;
    int channels = 0;
    GLenum textureType;

public:
    Texture(const std::string& filePath);
    Texture(const std::vector<std::string>& faces);
    ~Texture();

    void bind(GLuint textureUnit = 0) const;
    void unbind() const;
};