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
#include <VdkException.h>
#include "VDK_Debug/DebugMain.h"


namespace vdk_basic_components
{

CameraComponent::CameraComponent(const CameraComponent& other)
{
    Ogre::SceneManager* sceneManager = vdk_render::RenderManager::getInstance()->getSceneManager();

    _transform = getGameObject()->getComponent<vdk_EC::Transform>();
    _cam = sceneManager->createCamera(_cam->getName() + "copy");
    _cam->setNearClipDistance(other._cam->getNearClipDistance());
    _cam->setFarClipDistance(other._cam->getFarClipDistance());
    _cam->setFOVy(other._cam->getFOVy());

    _cam->setAutoAspectRatio(true);

    _camSceneNode = sceneManager->getRootSceneNode()->createChildSceneNode();
    _camSceneNode->attachObject(_cam);

    _viewport = vdk_render::RenderManager::getInstance()->getOgreWindow()->addViewport(_cam);
    _viewport->setBackgroundColour(Ogre::ColourValue(0.4, 0.4, 0.8));
}

void CameraComponent::onSceneChange(const vdk_EC::Scene* scene) 
{
    
}

void CameraComponent::changeFov(int newFov)
{
    _cam->setFOVy(Ogre::Degree(newFov));
}

bool CameraComponent::toggleLockMouse()
{
    return vdk_render::RenderManager::getInstance()->toggleLockMouse();
}

void CameraComponent::initSerializedFields(
    std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{
    try {
        Ogre::SceneManager* sceneManager = vdk_render::RenderManager::getInstance()->getSceneManager();

        _cam = sceneManager->createCamera(getValue<std::string>(map, "cameraName"));

        auto iterator = map.find("nearClipDistance");
        if (iterator != map.end() && iterator->second.getCastedBasicValue<float>() > 0)
            _cam->setNearClipDistance(iterator->second.getCastedBasicValue<float>());
        else
        {
            vdk_debug::warning("Error creando camara, no hay valor de nearClipDistance. Usando valor predeterminado (0.5).");
            _cam->setNearClipDistance(0.5);
        }

        iterator = map.find("farClipDistance");
        if (iterator != map.end())
            _cam->setFarClipDistance(iterator->second.getCastedBasicValue<float>());
        else
        {
            vdk_debug::warning("Error creando camara, no hay valor de farClipDistance. Usando valor predeterminado (1000).");
			_cam->setFarClipDistance(1000);
        }
			
        iterator = map.find("fieldOfView");
        if (iterator != map.end())
            changeFov(iterator->second.getCastedBasicValue<float>());
        else
        {
            vdk_debug::warning("Error creando camara, no hay valor de fieldOfView. Usando valor predeterminado (60).");
            changeFov(60);
        }

        _cam->setAutoAspectRatio(true);

        _camSceneNode = sceneManager->getRootSceneNode()->createChildSceneNode();
        _camSceneNode->attachObject(_cam);

        _viewport = vdk_render::RenderManager::getInstance()->getOgreWindow()->addViewport(_cam);
        _viewport->setBackgroundColour(Ogre::ColourValue(0.4, 0.4, 0.8));
    }
    catch (vdk_Utils::VdkException& e)
    {
        throw vdk_Utils::VdkException(("Error inicializando cámara de la entidad ", getGameObject()->getUID(), e.what()));
    }
	catch (Ogre::Exception & e)
	{
		vdk_debug::error(("Error creando camara. La excepción de Ogre dice:", e.getDescription()));
	}
	
}

void CameraComponent::awake()
{
    _transform = getGameObject()->getComponent<vdk_EC::Transform>();
	Ogre::Vector3 posVec = vdk_render::RenderManager::vektorToOgre(_transform->getRelativePosition());
    _camSceneNode->setPosition(posVec);
	Ogre::Quaternion rotQuat = vdk_render::RenderManager::katernionToOgre(_transform->getRelativeRotation());
	_camSceneNode->setOrientation(rotQuat);

    // default lookat
    //_transform->lookAt(vdk_Utils::Vektor3(0, 0, 0));
}

void CameraComponent::start()
{
    
   
}

void CameraComponent::update()
{
    Ogre::Vector3 posVec = vdk_render::RenderManager::vektorToOgre(_transform->getAbsolutePosition());
    _camSceneNode->setPosition(posVec.x, posVec.y, posVec.z);
    Ogre::Quaternion quat = vdk_render::RenderManager::katernionToOgre(_transform->getRelativeRotation());
    _camSceneNode->setOrientation(quat);
}

void CameraComponent::onDestroy()
{
    Ogre::SceneManager* sceneManager = vdk_render::RenderManager::getInstance()->getSceneManager();

    sceneManager->destroyCamera("CameraMain");

    
    vdk_render::RenderManager::getInstance()->getOgreWindow()->removeViewport(_viewport->getZOrder());
}


}

