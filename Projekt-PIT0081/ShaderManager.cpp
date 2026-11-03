#include "ShaderManager.h"
#include "Shader.h"
#include "ShaderProgram.h"
#include "Camera.h"

ShaderManager::~ShaderManager()
{
    clear();
}

void ShaderManager::clear()
{
    for (auto sp : shaderPrograms)
    {
        delete sp;
    }
    shaderPrograms.clear();

    for (auto sh : shaders)
    {
        delete sh;
    }
    shaders.clear();
}

ShaderProgram* ShaderManager::createProgram(const char* vertexPath, const char* fragmentPath, Camera* camera)
{
    Shader* vs = new Shader(GL_VERTEX_SHADER, vertexPath);
    Shader* fs = new Shader(GL_FRAGMENT_SHADER, fragmentPath);

    shaders.push_back(vs);
    shaders.push_back(fs);

    ShaderProgram* sp = new ShaderProgram(vs, fs);
    shaderPrograms.push_back(sp);

    if (camera != nullptr)
    {
        camera->addObserver(sp);
    }

    return sp;
}