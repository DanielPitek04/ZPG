#pragma once

#include "Light.h"
#include "ShaderProgram.h"
#include <glm/glm.hpp>

class LightFactory 
{
public:
    static void createMainLight(Light* light, ShaderProgram* spAmbient, ShaderProgram* spLambert, ShaderProgram* spPhong, ShaderProgram* spBlinn);
    static void createForestLight(Light* forestLight, ShaderProgram* spTree, ShaderProgram* spClock, ShaderProgram* spForestLambert);
    static void createClassroomLight(Light* classroomLight, ShaderProgram* a, ShaderProgram* l, ShaderProgram* p, ShaderProgram* b);
};