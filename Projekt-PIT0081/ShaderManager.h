#ifndef SHADERMANAGER_H
#define SHADERMANAGER_H

#include <vector>
#include <string>
#include "Shader.h"
#include "ShaderProgram.h"

class ShaderManager {
private:
    std::vector<Shader*> shaders;
    std::vector<ShaderProgram*> shaderPrograms;

public:
    ShaderManager() = default;
    ~ShaderManager();

    ShaderProgram* createProgram(const char* vertexPath,const char* fragmentPath, Camera* camera = nullptr);

    void clear();
};

#endif