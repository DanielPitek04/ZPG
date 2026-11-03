#pragma once
#include <glad/gl.h>
#include <cstddef>
#include <string>

class Model
{
private:
    GLuint vao = 0;
    GLuint vbo = 0;
    GLuint ibo = 0;      
    int vertexCount = 0;
    int indexCount = 0;  
    int floatsPerVertex = 0;
    bool textured = false;
    bool useIndices = false; 

public:
    Model(const float* vertices, size_t size, int floatsPerVertex, bool normalFirst = false);
    Model(const std::string& filePath);

    ~Model();

    void draw() const;
    bool hasColor() const;
};