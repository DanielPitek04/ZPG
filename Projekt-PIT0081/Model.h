#pragma once

#include <glad/gl.h>
#include <cstddef>

class Model 
{
private:
    GLuint vao;
    GLuint vbo;
    int vertexCount;
    int floatsPerVertex;
    bool textured = false;

public:
    Model(const float* vertices, size_t size, int floatsPerVertex, bool normalFirst = false);
    ~Model();

    void draw() const;
    bool hasColor() const;
};