#include "ModelLoader.h"
#include <iostream>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <assimp/material.h>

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

    aiMesh* mesh = scene->mMeshes[0];
    data.vertexCount = mesh->mNumVertices;

    Vertex* pVertices = new Vertex[mesh->mNumVertices];
    std::memset(pVertices, 0, sizeof(Vertex) * mesh->mNumVertices);

    for (unsigned int i = 0; i < mesh->mNumVertices; i++)
    {
        if (mesh->HasPositions())
        {
            pVertices[i].Position[0] = mesh->mVertices[i].x;
            pVertices[i].Position[1] = mesh->mVertices[i].y;
            pVertices[i].Position[2] = mesh->mVertices[i].z;
        }

        if (mesh->HasNormals())
        {
            pVertices[i].Normal[0] = mesh->mNormals[i].x;
            pVertices[i].Normal[1] = mesh->mNormals[i].y;
            pVertices[i].Normal[2] = mesh->mNormals[i].z;
        }

        if (mesh->HasTextureCoords(0))
        {
            pVertices[i].Texture[0] = mesh->mTextureCoords[0][i].x;
            pVertices[i].Texture[1] = mesh->mTextureCoords[0][i].y;
        }
    }

    unsigned int* pIndices = nullptr;
    if (mesh->HasFaces())
    {
        data.indexCount = mesh->mNumFaces * 3;
        pIndices = new unsigned int[data.indexCount];
        for (unsigned int i = 0; i < mesh->mNumFaces; i++)
        {
            pIndices[i * 3] = mesh->mFaces[i].mIndices[0];
            pIndices[i * 3 + 1] = mesh->mFaces[i].mIndices[1];
            pIndices[i * 3 + 2] = mesh->mFaces[i].mIndices[2];
        }
    }

    glGenVertexArrays(1, &data.vao);
    glBindVertexArray(data.vao);

    glGenBuffers(1, &data.vbo);
    glBindBuffer(GL_ARRAY_BUFFER, data.vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * mesh->mNumVertices, pVertices, GL_STATIC_DRAW);

    if (pIndices)
    {
        glGenBuffers(1, &data.ibo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, data.ibo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * data.indexCount, pIndices, GL_STATIC_DRAW);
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