#include "CameraComponent.h"

#include <OgreCamera.h>
#include <OgreSceneNode.h>
#include <OgreSceneManager.h>
#include <OgreRenderWindow.h>
#include <OgreViewport.h>

#include <VDK_EC/Scene.h>
#include "VDK_Render/RenderManager.h"

#include <iostream>


namespace vdk_basic_components
{

void CameraComponent::initSerializedFields(
    std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{
    Ogre::SceneManager *sceneManager = vdk_render::RenderManager::getInstance()->getSceneManager();

    _cam = sceneManager->createCamera("CameraMain");
    _cam->setNearClipDistance(5);
    _cam->setFarClipDistance(999999);

    _camSceneNode = sceneManager->getRootSceneNode()->createChildSceneNode();
    _camSceneNode->attachObject(_cam);
    _camSceneNode->setPosition(0,0,200);
    _camSceneNode->lookAt(Ogre::Vector3(0, 0, 0), Ogre::Node::TS_WORLD);

    _viewport = vdk_render::RenderManager::getInstance()->getOgreWindow()->addViewport(_cam);
    _viewport->setBackgroundColour(Ogre::ColourValue(0.4, 0.8, 0.4));

    //sceneManager->getRootSceneNode()->createChildSceneNode();

}


void CameraComponent::start()
{

    
    
   
}

void CameraComponent::update()
{

}

void CameraComponent::onDestroy()
{

}


}

