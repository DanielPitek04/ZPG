#include "Model.h"
#include "ModelLoader.h"
#include <glad/gl.h>

Model::Model(const float* vertices, size_t size, int floatsPerVertex, bool normalFirst)
    : vao(0), vbo(0), ibo(0), vertexCount(0), indexCount(0), floatsPerVertex(floatsPerVertex), textured(false), useIndices(false)
{
    vertexCount = static_cast<int>(size / (floatsPerVertex * sizeof(float)));

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, floatsPerVertex * sizeof(float), (GLvoid*)0);

    if (floatsPerVertex >= 9)
    {
        glEnableVertexAttribArray(1);
        glEnableVertexAttribArray(2);

        if (normalFirst)
        {
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, floatsPerVertex * sizeof(float), (GLvoid*)(3 * sizeof(float)));
            glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, floatsPerVertex * sizeof(float), (GLvoid*)(6 * sizeof(float)));
        }
        else
        {
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, floatsPerVertex * sizeof(float), (GLvoid*)(6 * sizeof(float)));
            glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, floatsPerVertex * sizeof(float), (GLvoid*)(3 * sizeof(float)));
        }
    }
    else if (floatsPerVertex == 8)
    {
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (GLvoid*)(3 * sizeof(float)));

        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (GLvoid*)(6 * sizeof(float)));
    }
    else
    {
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, floatsPerVertex * sizeof(float), (GLvoid*)(3 * sizeof(float)));
    }

    glBindVertexArray(0);
}

Model::Model(const std::string& filePath)
    : floatsPerVertex(8), textured(true), useIndices(true)
{
    MeshData data = ModelLoader::loadModelFromFile(filePath);

    this->vao = data.vao;
    this->vbo = data.vbo;
    this->ibo = data.ibo;
    this->vertexCount = data.vertexCount;
    this->indexCount = data.indexCount;
    this->useIndices = (data.indexCount > 0);
}

Model::~Model()
{
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ibo);
}

void Model::draw() const
{
    glBindVertexArray(vao);

    if (useIndices)
    {
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    }
    else
    {
        glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    }

    glBindVertexArray(0);
}

bool Model::hasColor() const
{
    return floatsPerVertex >= 9;
}