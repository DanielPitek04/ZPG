#ifndef TRANSFORMATION_H
#define TRANSFORMATION_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Transformation
{
private:
    glm::mat4 modelMatrix;
public:
    Transformation();
    ~Transformation();

    void reset();
    void translate(float x, float y, float z);
    void rotate(float angle, float x, float y, float z); 
    void scale(float s);

    glm::mat4 getMatrix() const;
};

#endif