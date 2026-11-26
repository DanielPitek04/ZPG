#include "TextureFactory.h"

std::vector<Texture*> TextureFactory::createTextures(ResourceManager& rm)
{
    std::vector<std::string> forestSkyboxFaces =
    {
        "Texture/forest_cubemap/posx.jpg",
        "Texture/forest_cubemap/negx.jpg",
        "Texture/forest_cubemap/posy.jpg",
        "Texture/forest_cubemap/negy.jpg",
        "Texture/forest_cubemap/posz.jpg",
        "Texture/forest_cubemap/negz.jpg"
    };

    std::vector<std::string> nightSkyboxFaces =
    {
        "Texture/night_cubemap/px.jpg",
        "Texture/night_cubemap/nx.jpg",
        "Texture/night_cubemap/py.jpg",
        "Texture/night_cubemap/ny.jpg",
        "Texture/night_cubemap/pz.jpg",
        "Texture/night_cubemap/nz.jpg"
    };

    std::vector<Texture*> textures =
    {
        new Texture("Texture/shrek.png"),
        new Texture("Texture/fiona.png"),
        new Texture("Texture/wooden_fence.jpg"),
        new Texture("Texture/T_EB408.png"),
        new Texture("Texture/T_door_basecolor.png"),
        new Texture(forestSkyboxFaces),
        new Texture("Texture/T_Whiteboard_BaseColor.png"),
        new Texture("Texture/Plastic_baseColor.jpg"),
        new Texture("Texture/white_wood.png"),
        new Texture("Texture/grass.png"),
		new Texture(nightSkyboxFaces),
		new Texture("Texture/firefly.png"),
		new Texture("Texture/cabin.png"),
		new Texture("Texture/monster.jpg"),
        new Texture("Texture/mushroom.jpg"),
        new Texture("Texture/stone.jpg"),
		new Texture("Texture/crystal.jpg"),
		new Texture("Texture/wall.png"),
        new Texture("Texture/car.png")
    };

    for (Texture* tex : textures)
    {
        rm.addTexture(tex);
    }

    return textures;
}