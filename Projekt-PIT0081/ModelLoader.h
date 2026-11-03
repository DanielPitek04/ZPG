#pragma once

#include <glad/gl.h>
#include <string>
#include <vector>
#include "Material.h"

struct Vertex 
{
    float Position[3];
    float Normal[3];
    float Texture[2];
};

struct MeshData 
{
    GLuint vao = 0;
    GLuint vbo = 0;
    GLuint ibo = 0;
    int vertexCount = 0;
    int indexCount = 0;
    std::vector<Material> materials;
};

class ModelLoader
{
public:
    static MeshData loadModelFromFile(const std::string& fileName);
};