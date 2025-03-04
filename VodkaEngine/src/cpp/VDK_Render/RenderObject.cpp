#include "RenderObject.h"
#include "RenderManager.h"
#include <OgreSceneNode.h>
#include <OgreEntity.h>
#include <OgreSceneManager.h>

namespace vdk_render
{
RenderObject::RenderObject(std::string name)
{
    rdrManager = vdk_render::RenderManager::getInstance();
    Ogre::SceneManager *sM = rdrManager->getSceneManager();

    OgreEnt = sM->createEntity(name);
    node = sM->getRootSceneNode()->createChildSceneNode();
    node->attachObject(OgreEnt);
}

VDK_API void RenderObject::Update()
{
    //transform.get() noseke noseke
}

VDK_API void RenderObject::setScale(float x, float y, float z)
{
    node->setScale(x, y, z);
}

VDK_API void RenderObject::setPos(float x, float y, float z)
{
    node->setPosition(x, y, z);
}

RenderObject::~RenderObject()
{
    //cuidado con este método, xq ogre se caga encima en ocasiones
    /*Ogre::SceneManager *sM = rdrManager->getSceneManager();

    sM->destroyEntity(OgreEnt);
    node->getParentSceneNode()->removeChild(node);
    sM->destroySceneNode(node);*/
}



}