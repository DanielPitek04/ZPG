#include "TextureFactory.h"

std::vector<Texture*> TextureFactory::createTextures(ResourceManager& rm)
{
    std::vector<std::string> skyboxFaces =
    {
        "Texture/cubemap/posx.jpg",
        "Texture/cubemap/negx.jpg",
        "Texture/cubemap/posy.jpg",
        "Texture/cubemap/negy.jpg",
        "Texture/cubemap/posz.jpg",
        "Texture/cubemap/negz.jpg"
    };

    std::vector<Texture*> textures =
    {
        new Texture("Texture/shrek.png"),
        new Texture("Texture/fiona.png"),
        new Texture("Texture/wooden_fence.jpg"),
        new Texture("Texture/T_EB408.png"),
        new Texture("Texture/T_door_basecolor.png"),
        new Texture(skyboxFaces),
        new Texture("Texture/T_Whiteboard_BaseColor.png"),
        new Texture("Texture/Plastic_baseColor.jpg"),
        new Texture("Texture/white_wood.png"),
        new Texture("Texture/grass.png")
    };

    for (Texture* tex : textures)
    {
        rm.addTexture(tex);
    }

    return textures;
}