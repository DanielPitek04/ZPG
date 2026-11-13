#pragma once

#include <vector>
#include "Texture.h"
#include "ResourceManager.h"

class TextureFactory 
{
public:
    static std::vector<Texture*> createTextures(ResourceManager& rm);
};