#ifndef MODEL_H
#define MODEL_H

#include <glad/gl.h>

class Model 
{
private:
    GLuint vao; 
    GLuint vbo;
    int vertexCount;

public:
    Model(const float* vertices, size_t size);
    ~Model();

    void draw() const;
};

#endif