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

GLuint Model::createInstanceBuffer(const std::vector<glm::mat4>& matrices)
{
    GLuint instanceVBO = 0;
    glGenBuffers(1, &instanceVBO);
    glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
    glBufferData(GL_ARRAY_BUFFER, matrices.size() * sizeof(glm::mat4), matrices.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    return instanceVBO;
}

void Model::drawInstanced(GLuint instanceVBO, GLsizei instanceCount) const
{
    if (instanceVBO == 0 || instanceCount <= 0 || vao == 0)
    {
        return;
    }

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);

    for (int i = 0; i < 4; ++i)
    {
        GLuint loc = 3 + i;
        glEnableVertexAttribArray(loc);
        glVertexAttribPointer(loc, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), reinterpret_cast<const void*>(sizeof(glm::vec4) * i));
        glVertexAttribDivisor(loc, 1);
    }

    if (useIndices)
    {
        glDrawElementsInstanced(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, nullptr, instanceCount);
    }
    else
    {
        glDrawArraysInstanced(GL_TRIANGLES, 0, vertexCount, instanceCount);
    }

    for (int i = 0; i < 4; ++i)
    {
        GLuint loc = 3 + i;
        glVertexAttribDivisor(loc, 0);
        glDisableVertexAttribArray(loc);
    }

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

bool Model::hasColor() const
{
    return floatsPerVertex >= 9;
}