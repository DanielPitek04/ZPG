#include "ModelLoader.h"
#include <iostream>
#include <cstring>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <assimp/material.h>
#include <glm/glm.hpp>

MeshData ModelLoader::loadModelFromFile(const std::string& fileName)
{
    MeshData data;
    Assimp::Importer importer;

    unsigned int importOptions = aiProcess_Triangulate
        | aiProcess_OptimizeMeshes
        | aiProcess_JoinIdenticalVertices
        | aiProcess_CalcTangentSpace;

    const aiScene* scene = importer.ReadFile(fileName, importOptions);

    if (!scene || !scene->HasMeshes())
    {
        std::cerr << "ModelLoader Error: Could not load " << fileName << "\n" << importer.GetErrorString() << std::endl;
        return data;
    }

    for (unsigned int i = 0; i < scene->mNumMaterials; i++)
    {
        const aiMaterial* mat = scene->mMaterials[i];
        aiColor4D diffuse(0.8f, 0.8f, 0.8f, 1.0f);
        aiColor4D ambient(0.2f, 0.2f, 0.2f, 1.0f);
        aiColor4D specular(0.0f, 0.0f, 0.0f, 1.0f);

        aiGetMaterialColor(mat, AI_MATKEY_COLOR_DIFFUSE, &diffuse);
        aiGetMaterialColor(mat, AI_MATKEY_COLOR_AMBIENT, &ambient);
        aiGetMaterialColor(mat, AI_MATKEY_COLOR_SPECULAR, &specular);

        Material material;
        material.color = glm::vec3(diffuse.r, diffuse.g, diffuse.b);
        material.ambientStrength = ambient.r;
        material.specularStrength = specular.r;

        float shininess = 32.0f;
        if (AI_SUCCESS == aiGetMaterialFloat(mat, AI_MATKEY_SHININESS, &shininess))
        {
            material.shininess = shininess;
        }

        data.materials.push_back(material);
    }

    size_t totalVertices = 0;
    size_t totalIndices = 0;
    for (unsigned int m = 0; m < scene->mNumMeshes; m++)
    {
        totalVertices += scene->mMeshes[m]->mNumVertices;
        if (scene->mMeshes[m]->HasFaces())
        {
            totalIndices += scene->mMeshes[m]->mNumFaces * 3;
        }
    }

    Vertex* pVertices = new Vertex[totalVertices];
    unsigned int* pIndices = new unsigned int[totalIndices];

    size_t vertexOffset = 0;
    size_t indexOffset = 0;

    for (unsigned int m = 0; m < scene->mNumMeshes; m++)
    {
        aiMesh* mesh = scene->mMeshes[m];

        for (unsigned int i = 0; i < mesh->mNumVertices; i++)
        {
            Vertex v;
            std::memset(&v, 0, sizeof(Vertex));

            if (mesh->HasPositions())
            {
                v.Position[0] = mesh->mVertices[i].x;
                v.Position[1] = mesh->mVertices[i].y;
                v.Position[2] = mesh->mVertices[i].z;
            }

            if (mesh->HasNormals())
            {
                v.Normal[0] = mesh->mNormals[i].x;
                v.Normal[1] = mesh->mNormals[i].y;
                v.Normal[2] = mesh->mNormals[i].z;
            }

            if (mesh->HasTextureCoords(0))
            {
                v.Texture[0] = mesh->mTextureCoords[0][i].x;
                v.Texture[1] = mesh->mTextureCoords[0][i].y;
            }

            pVertices[vertexOffset + i] = v;
        }

        if (mesh->HasFaces())
        {
            for (unsigned int i = 0; i < mesh->mNumFaces; i++)
            {
                pIndices[indexOffset + i * 3 + 0] = mesh->mFaces[i].mIndices[0] + vertexOffset;
                pIndices[indexOffset + i * 3 + 1] = mesh->mFaces[i].mIndices[1] + vertexOffset;
                pIndices[indexOffset + i * 3 + 2] = mesh->mFaces[i].mIndices[2] + vertexOffset;
            }
            indexOffset += mesh->mNumFaces * 3;
        }

        vertexOffset += mesh->mNumVertices;
    }

    data.vertexCount = totalVertices;
    data.indexCount = totalIndices;

    glGenVertexArrays(1, &data.vao);
    glBindVertexArray(data.vao);

    glGenBuffers(1, &data.vbo);
    glBindBuffer(GL_ARRAY_BUFFER, data.vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * totalVertices, pVertices, GL_STATIC_DRAW);

    if (totalIndices > 0)
    {
        glGenBuffers(1, &data.ibo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, data.ibo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * totalIndices, pIndices, GL_STATIC_DRAW);
    }

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)(0));

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)(3 * sizeof(GLfloat)));

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)(6 * sizeof(GLfloat)));

    glBindVertexArray(0);

    delete[] pVertices;
    if (pIndices)
    {
        delete[] pIndices;
    }

    return data;
}