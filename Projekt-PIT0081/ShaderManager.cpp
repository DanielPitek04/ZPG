#include "ShaderManager.h"

ShaderManager::~ShaderManager() 
{
    for (auto sp : shaderPrograms) delete sp;
    for (auto sh : shaders) delete sh;
}

ShaderProgram* ShaderManager::createProgram(const char* vertexPath, const char* fragmentPath) 
{
    Shader* vs = new Shader(GL_VERTEX_SHADER, vertexPath);
    Shader* fs = new Shader(GL_FRAGMENT_SHADER, fragmentPath);

    shaders.push_back(vs);
    shaders.push_back(fs);

    ShaderProgram* sp = new ShaderProgram(vs, fs);
    shaderPrograms.push_back(sp);

    return sp;
}