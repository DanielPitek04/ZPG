#include "Scene.h"
#include "Translate.h"
#include "Scale.h"
#include "CompositeTransformation.h"

Scene::Scene() {}

Scene::~Scene()
{
    for (auto obj : objects)
    {
        delete obj;
    }
    objects.clear();

    delete skybox;
    skybox = nullptr;
}

void Scene::addObject(DrawableObject* obj)
{
    if (obj != nullptr)
    {
        objects.push_back(obj);
    }
}

void Scene::removeObject(int index)
{
    if (index >= 0 && index < static_cast<int>(objects.size()))
    {
        delete objects[index];
        objects.erase(objects.begin() + index);
    }
}

void Scene::plantObject(glm::vec3 pos, int selectedIndex)
{
    if (selectedIndex < 0 || selectedIndex >= static_cast<int>(objects.size()))
    {
        printf("Nothing selected - middle click an object first\n");
        return;
    }

    DrawableObject* source = objects[selectedIndex];

    CompositeTransformation* newTransform = new CompositeTransformation();
    newTransform->addTransformation(new Translate(pos.x, pos.y, pos.z));
    newTransform->addTransformation(new Scale(0.1f));

    DrawableObject* newObj = new DrawableObject(source->getModel(), source->getShaderProgram(), newTransform);

    newObj->setMaterial(source->getMaterial());

    if (source->getTexture() != nullptr)
    {
        newObj->setTexture(source->getTexture());
    }

    objects.push_back(newObj);
}

void Scene::setSkybox(DrawableObject* sb)
{
    if (skybox != sb)
    {
        delete skybox;
        skybox = sb;
    }
}

void Scene::draw() const
{
    if (skybox != nullptr)
    {
        glDepthFunc(GL_LEQUAL); 
        glDepthMask(GL_FALSE);   

        skybox->draw();

        glDepthMask(GL_TRUE);    
        glDepthFunc(GL_LESS);    
    }

    glEnable(GL_STENCIL_TEST);
    glStencilMask(0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

    for (size_t i = 0; i < objects.size(); ++i)
    {
        GLint id = 0;
        if (i < 255)
        {
            id = static_cast<GLint>(i + 1);
        }

        glStencilFunc(GL_ALWAYS, id, 0xFF);
        objects[i]->draw();
    }

    glDisable(GL_STENCIL_TEST);
}