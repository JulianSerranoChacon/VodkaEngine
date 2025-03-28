#include "CameraComponent.h"

#include <OgreCamera.h>
#include <OgreSceneNode.h>
#include <OgreEntity.h>
#include <OgreSceneManager.h>
#include <OgreRenderWindow.h>
#include <OgreViewport.h>

#include <VDK_EC/Scene.h>
#include "VDK_Render/RenderManager.h"
#include "VDK_Utils/Vektor.h"
#include <VDK_EC/Transform.h>

#include <iostream>


namespace vdk_basic_components
{

void CameraComponent::lookAt(vdk_Utils::Vektor3 pos)
{
    _camSceneNode->lookAt(Ogre::Vector3(pos.getX(), pos.getY(), pos.getZ()), Ogre::Node::TS_WORLD);
}

void CameraComponent::changeFov(int newFov)
{
    _cam->setFOVy(Ogre::Degree(newFov));
}


void CameraComponent::initSerializedFields(
    std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{
    Ogre::SceneManager *sceneManager = vdk_render::RenderManager::getInstance()->getSceneManager();

    _cam = sceneManager->createCamera("CameraMain");

    auto iterator = map.find("nearClipDistance");
    if(iterator != map.end())
        _cam->setNearClipDistance(iterator->second.getCastedBasicValue<int>());
    else
        throw new std::runtime_error("Error creando camara, no hay valor de nearClipDistance");

    iterator = map.find("farClipDistance");
    if(iterator != map.end())
        _cam->setNearClipDistance(iterator->second.getCastedBasicValue<int>());
    else
        throw new std::runtime_error("Error creando camara, no hay valor de farClipDistance");

    iterator = map.find("fov");
    if(iterator != map.end())
        changeFov(iterator->second.getCastedBasicValue<int>());
    else
        throw new std::runtime_error("Error creando camara, no hay valor de fov");


    _camSceneNode = sceneManager->getRootSceneNode()->createChildSceneNode();
    _camSceneNode->attachObject(_cam);
    
    // default lookat
    _camSceneNode->lookAt(Ogre::Vector3(0, 0, 0), Ogre::Node::TS_WORLD);


    _viewport = vdk_render::RenderManager::getInstance()->getOgreWindow()->addViewport(_cam);
    _viewport->setBackgroundColour(Ogre::ColourValue(0.4, 0.4, 0.8));
}

void CameraComponent::awake()
{
    _transform = getGameObject()->getComponent<vdk_EC::Transform>();
    _camSceneNode->setPosition(_transform->getAbsolutePosition().toOgreVec());
}

void CameraComponent::start()
{
    
   
}

void CameraComponent::update()
{
    _camSceneNode->setPosition(_transform->getAbsolutePosition().toOgreVec());
}

void CameraComponent::onDestroy()
{

}


}

