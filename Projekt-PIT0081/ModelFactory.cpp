#include "ModelFactory.h"
#include "Models/sphere.h" 
#include "Models/PIT0081.h"
#include "Models/tree.h"  
#include "Models/bushes.h" 
#include "Models/earth.h"
#include "Models/sun.h"
#include "Models/moon.h"
#include "Models/star.h"
#include "Models/plain.h"
#include "Models/clock.h"
#include "Models/clock_pillar.h"
#include "Models/ufo.h"
#include "Models/mars.h"
#include "Models/triangle.h"
#include "Models/plainTex.h"

void ModelFactory::createModels(ResourceManager& rm)
{
    rm.addModel(new Model(points, sizeof(points), 6));
    rm.addModel(new Model(triangleVertices, sizeof(triangleVertices), 6));
    rm.addModel(new Model(sphere, sizeof(sphere), 6));
    rm.addModel(new Model(earth, sizeof(earth), 9));
    rm.addModel(new Model(sun, sizeof(sun), 9));
    rm.addModel(new Model(moon, sizeof(moon), 9));
    rm.addModel(new Model(star, sizeof(star), 6));
    rm.addModel(new Model(tree, sizeof(tree), 6));
    rm.addModel(new Model(bushes, sizeof(bushes), 6));
    rm.addModel(new Model(plain, sizeof(plain), 6));
    rm.addModel(new Model(clockModel, sizeof(clockModel), 9, true));
    rm.addModel(new Model(clockPillar, sizeof(clockPillar), 6));
    rm.addModel(new Model(ufo, sizeof(ufo), 9));
    rm.addModel(new Model(mars, sizeof(mars), 9));
    rm.addModel(new Model(texturedPlainVertices, sizeof(texturedPlainVertices), 8));
    rm.addModel(new Model("Models/shrek/shrek.obj"));
    rm.addModel(new Model("Models/shrek/fiona.obj"));
    rm.addModel(new Model("Models/shrek/toiled.obj"));
    rm.addModel(new Model("Models/skybox/skybox.obj"));
    rm.addModel(new Model("Models/EB408/EB408.obj"));
    rm.addModel(new Model("Models/door/Door.obj"));
    rm.addModel(new Model("Models/Whiteboard/Whiteboard.obj"));
    rm.addModel(new Model("Models/lightbulb/chandelier.obj"));
    rm.addModel(new Model("Models/school_table/table.obj"));
    rm.addModel(new Model("Models/teren/teren.obj"));
	rm.addModel(new Model("Models/firefly/firefly.obj"));
	rm.addModel(new Model("Models/old_cabin/old_cabin.obj"));
    rm.addModel(new Model("Models/monster/monster.obj"));
	rm.addModel(new Model("Models/mushromms/mushromms.obj"));
	rm.addModel(new Model("Models/stone/stone.obj"));
	rm.addModel(new Model("Models/crystal/crystal.obj"));
	rm.addModel(new Model("Models/wall/zed.obj"));
	rm.addModel(new Model("Models/car/car.obj"));
}