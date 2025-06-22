#include "CameraComponent.h"

#include <OgreCamera.h>
#include <OgreSceneNode.h>
#include <OgreEntity.h>
#include <OgreSceneManager.h>
#include <OgreRenderWindow.h>
#include <OgreViewport.h>

#include <VDK_EC/Scene.h>
#include "VDK_Render/RenderManager.h"
#include <VDK_EC/Transform.h>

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
    _viewport->setBackgroundColour(Ogre::ColourValue(0.4f, 0.4f, 0.8f));
    farClipDistance = other.farClipDistance;
    fieldOfView = other.fieldOfView;
    nearCliptDistance = other.nearCliptDistance;
}

void CameraComponent::onSceneChange(const vdk_EC::Scene* scene) 
{
    
}

void CameraComponent::changeFov(float newFov)
{
    _cam->setFOVy(Ogre::Degree(newFov));
}

void CameraComponent::initSerializedFields(
    std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{
    try {
       
        auto iterator = map.find("nearClipDistance");
        if (iterator != map.end() && iterator->second.getCastedBasicValue<float>() > 0) {
			nearCliptDistance = iterator->second.getCastedBasicValue<float>();
            assert( nearCliptDistance >= 0.0 && "No se permiten valores de frustrum negativos" );
            if (nearCliptDistance < 0.0) {
                throw vdk_Utils::VdkException( "No se permiten valores de frustrum negativos" );
            }
        }
        else
        {
            vdk_debug::warning(vdk_debug::getLoc(), "Error creando camara, no hay valor de nearClipDistance. Usando valor predeterminado (0.5).");
			nearCliptDistance = 0.5;
        }

        iterator = map.find("farClipDistance");
        if (iterator != map.end())
        { 
			farClipDistance = iterator->second.getCastedBasicValue<float>();
            assert( farClipDistance >= 0.0 && "No se permiten valores de frustrum negativos" );
            if (farClipDistance < 0.0) {
                throw vdk_Utils::VdkException( "No se permiten valores de frustrum negativos" );
            }
        }
        else
        {
            vdk_debug::warning(vdk_debug::getLoc(), "Error creando camara, no hay valor de farClipDistance. Usando valor predeterminado (1000).");
			farClipDistance = 1000;
        }
			
        iterator = map.find("fieldOfView");
        if (iterator != map.end())
			fieldOfView = iterator->second.getCastedBasicValue<float>();
        else
        {
            vdk_debug::warning(vdk_debug::getLoc(), "Error creando camara, no hay valor de fieldOfView. Usando valor predeterminado (60).");
            fieldOfView = 60;
        }

        try
        {
            backgroundColor = getVektor3(map, "backgroundColor"); 
        }
        catch (...)
        {
            vdk_debug::warning(vdk_debug::getLoc(), "Error creando camara, no hay valor de color de fondo. Usando valor predeterminado (azul claro).");
            backgroundColor = vdk_Utils::Vektor3(0.4f, 0.4f, 0.8f);
        }

        
    }
    catch (vdk_Utils::VdkException& e)
    {
        throw vdk_Utils::VdkException(("Error inicializando cámara de la entidad ", getGameObject()->getUID(), e.what()));
    }
	
	
}

void CameraComponent::awake()
{
    try {
        Ogre::SceneManager* sceneManager = vdk_render::RenderManager::getInstance()->getSceneManager();

        _cam = sceneManager->createCamera(std::to_string(getGameObject()->getUID()));
        _cam->setNearClipDistance(nearCliptDistance);
        _cam->setFarClipDistance(farClipDistance);
        changeFov(fieldOfView);

        _cam->setAutoAspectRatio(true);

        _camSceneNode = sceneManager->getRootSceneNode()->createChildSceneNode();
        _camSceneNode->attachObject(_cam);

        int i = vdk_render::RenderManager::getInstance()->getOgreWindow()->getNumViewports();
        int zorder;
        if (i > 0)
            zorder = vdk_render::RenderManager::getInstance()->getOgreWindow()->getViewport(i-1)->getZOrder() + 1;
        else
            zorder = 0;
            
        _viewport = vdk_render::RenderManager::getInstance()->getOgreWindow()->addViewport(_cam, zorder);
        _viewport->setBackgroundColour(Ogre::ColourValue(backgroundColor.getX(), backgroundColor.getY(), backgroundColor.getZ()));


        _transform = getGameObject()->getComponent<vdk_EC::Transform>();
        assert(_transform != nullptr);
	    Ogre::Vector3 posVec = vdk_render::RenderManager::vektorToOgre(_transform->getRelativePosition());
        _camSceneNode->setPosition(posVec);
	    Ogre::Quaternion rotQuat = vdk_render::RenderManager::katernionToOgre(_transform->getRelativeRotation());
	    _camSceneNode->setOrientation(rotQuat);


    }
    catch (Ogre::Exception& e)
    {
        throw vdk_Utils::VdkException(("Error creando camara. La excepción de Ogre dice:", e.getDescription().c_str()));
    }
    catch (vdk_Utils::VdkException& e)
    {
        throw vdk_Utils::VdkException(("Error inicializando cámara de la entidad ", getGameObject()->getUID(), e.what()));
    }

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
    Ogre::Quaternion quat = vdk_render::RenderManager::katernionToOgre(_transform->getAbsoluteRotation());
    _camSceneNode->setOrientation(quat);
}

void CameraComponent::onDestroy()
{
    Ogre::SceneManager* sceneManager = vdk_render::RenderManager::getInstance()->getSceneManager();

    sceneManager->destroyCamera("CameraMain");

    if (_viewport != nullptr) {
        vdk_render::RenderManager::getInstance()->getOgreWindow()->removeViewport(_viewport->getZOrder());
    }
}


}

