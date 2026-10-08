#ifndef MODEL_H
#define MODEL_H

#include <glad/gl.h>

class Model 
{
private:
    GLuint vao; 
    GLuint vbo;
    int vertexCount;
    int floatsPerVertex;

public:
    Model(const float* vertices, size_t size, int floatsPerVertex);
    ~Model();

    void draw() const;
};

#endif