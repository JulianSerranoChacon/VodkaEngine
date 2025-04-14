#include "LightComponent.h"

#include <OgreLight.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <iostream>

#include "VDK_Utils/Vektor.h"

#include "VDK_EC/Scene.h"
#include "VDK_EC/Transform.h"

#include "VDK_Render/RenderManager.h"

namespace vdk_basic_components
{

void LightComponent::start()
{
}

void LightComponent::initSerializedFields(
    std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{

    Ogre::SceneManager *sceneManager = vdk_render::RenderManager::getInstance()->getSceneManager();
    _light = sceneManager->createLight();

    // Obtener el tipo de luz
    auto iteratorLightType = map.find("lightType");
    if(iteratorLightType != map.end())
    {
        int lightTyp = iteratorLightType->second.getCastedBasicValue<int>();

        //if(lightTyp == "POINT")
        //    _lightType = Ogre::Light::LightTypes::LT_POINT;
        //else if(lightTyp == "DIRECTIONAL")
        //    _lightType = Ogre::Light::LightTypes::LT_DIRECTIONAL;
        //else if(lightTyp == "SPOT")
        //    _lightType = Ogre::Light::LightTypes::LT_SPOTLIGHT;
        //else if(lightTyp == "RECT")
        //    _lightType = Ogre::Light::LightTypes::LT_RECTLIGHT;
		if (lightTyp >= 0 && lightTyp <= 3)
			_lightType = static_cast<Ogre::Light::LightTypes>(lightTyp);
        else
            std::cerr
                << "Error creando luz, valor de lightType no válido. Usando valor predeterminado."
                << std::endl;
    } else
        std::cerr << "Error creando luz, no hay valor de lightType. Usando valor predeterminado."
                  << std::endl;

    // Obtener la dirección de la luz
    auto iteratorDirection = map.find("direction");
    if(iteratorDirection != map.end())
    {
        auto it = (*iteratorDirection->second.getMap()).begin();
        float x = 0, y = 0, z = 0;
        x = it->second.getCastedBasicValue<float>();
        it++;
        y = it->second.getCastedBasicValue<float>();
        it++;
        z = it->second.getCastedBasicValue<float>();

        _direction = new vdk_Utils::Vektor3(x, y, z);
    } else
        std::cerr << "Error creando luz, no hay valor de direction. Usando valor predeterminado."
                  << std::endl;

    // Obtener el estado de la luz
    auto iteratorActive = map.find("active");
    if(iteratorActive != map.end())
        _active = iteratorActive->second.getCastedBasicValue<bool>();
    else
        std::cerr << "Error creando luz, no hay valor de active. Usando valor predeterminado."
                  << std::endl;

    // Obtener el estado de las sombras
    auto iteratorCastShadows = map.find("castShadows");
    if(iteratorCastShadows != map.end())
        _castShadows = iteratorCastShadows->second.getCastedBasicValue<bool>();
    else
        std::cerr << "Error creando luz, no hay valor de castShadows. Usando valor predeterminado."
                  << std::endl;

    // Obtener la atenuación de la luz
    auto iteratorAttenuation = map.find("attenuation");
    if(iteratorAttenuation != map.end())
    {
        auto it = (*iteratorAttenuation->second.getMap()).begin();

        _attenuation.range = it->second.getCastedBasicValue<float>();
        it++;
        _attenuation.constant = it->second.getCastedBasicValue<float>();
        it++;
        _attenuation.linear = it->second.getCastedBasicValue<float>();
        it++;
        _attenuation.quadratic = it->second.getCastedBasicValue<float>();
    } else
        std::cerr << "Error creando luz, no hay valor de attenuation. Usando valor predeterminado."
                  << std::endl;

    // Obtener diffuseColor (struct RGBColor)
    auto iteratorDiffuseColor = map.find("diffuseColor");
    if(iteratorDiffuseColor != map.end())
    {
        auto it = (*iteratorDiffuseColor->second.getMap()).begin();

        _diffuseColor.red = it->second.getCastedBasicValue<float>();
        it++;
        _diffuseColor.green = it->second.getCastedBasicValue<float>();
        it++;
        _diffuseColor.blue = it->second.getCastedBasicValue<float>();
    } else
        std::cerr << "Error creando luz, no hay valor de diffuseColor. Usando valor predeterminado."
                  << std::endl;

    // Obtener specularColor (struct RGBColor)
    auto iteratorSpecularColor = map.find("specularColor");
    if(iteratorSpecularColor != map.end())
    {
        auto it = (*iteratorSpecularColor->second.getMap()).begin();

        _specularColor.red = it->second.getCastedBasicValue<float>();
        it++;
        _specularColor.green = it->second.getCastedBasicValue<float>();
        it++;
        _specularColor.blue = it->second.getCastedBasicValue<float>();
    } else
        std::cerr
            << "Error creando luz, no hay valor de specularColor. Usando valor predeterminado."
            << std::endl;

    // Obtener parametros de spotlight (struct SpotLightParams). Solo si _lightType es LT_SPOTLIGHT
    if(_lightType == Ogre::Light::LightTypes::LT_SPOTLIGHT)
    {
        auto iteratorSpotLightParams = map.find("spotLightParams");
        if(iteratorSpotLightParams != map.end())
        {
            auto it = (*iteratorSpotLightParams->second.getMap()).begin();

            _spotLightParams.innerAngle = it->second.getCastedBasicValue<float>();
            it++;
            _spotLightParams.outerAngle = it->second.getCastedBasicValue<float>();
            it++;
            _spotLightParams.falloff = it->second.getCastedBasicValue<float>();
        } else
            std::cerr << "Error creando luz, no hay valor de spotLightParams. Usando valor "
                         "predeterminado."
                      << std::endl;
    }

    // Obtener parametros de rectLight (struct RectLightParams). Solo si _lightType es LT_RECTANGLE
    if(_lightType == Ogre::Light::LightTypes::LT_RECTLIGHT)
    {
        auto iteratorRectLightParams = map.find("rectLightParams");
        if(iteratorRectLightParams != map.end())
        {
            auto it = (*iteratorRectLightParams->second.getMap()).begin();

            _rectLightParams.width = it->second.getCastedBasicValue<float>();
            it++;
            _rectLightParams.height = it->second.getCastedBasicValue<float>();
        } else
            std::cerr << "Error creando luz, no hay valor de rectLightParams. Usando valor "
                         "predeterminado."
                      << std::endl;
    }

    _lightSceneNode = sceneManager->getRootSceneNode()->createChildSceneNode();
    _lightSceneNode->attachObject(_light);
    _lightSceneNode->setPosition(0, 0, 0);

    refreshLight();


}

void LightComponent::awake()
{
    _transform = getGameObject()->getComponent<vdk_EC::Transform>();
    _lightSceneNode->setPosition(vdk_render::RenderManager::vektorToOgre(_transform->getAbsolutePosition()));
}

void LightComponent::update()
{
    _lightSceneNode->setPosition(vdk_render::RenderManager::vektorToOgre(_transform->getAbsolutePosition()));
}

void LightComponent::setLightType(uint8_t lightType)
{
    _lightType = lightType;
    refreshLight();
}

void LightComponent::setAttenuation(LightAttenuation attenuation)
{
    _attenuation = attenuation;
    refreshLight();
}

void LightComponent::pointAt(vdk_Utils::Vektor3 dir)
{
    _direction->setX(dir.getX());
    _direction->setY(dir.getY());
    _direction->setZ(dir.getZ());
    refreshLight();
}

void LightComponent::setDiffuseColor(float red, float green, float blue)
{
    _diffuseColor = {red, green, blue};
    refreshLight();
}

void LightComponent::setSpecularColor(float red, float green, float blue)
{
    _specularColor = {red, green, blue};
    refreshLight();
}

void LightComponent::setSpotLightParams(float innerAngle, float outerAngle, float falloff)
{
    _spotLightParams = {innerAngle, outerAngle, falloff};
    refreshLight();
}

void LightComponent::setActive(bool active)
{
    _light->setVisible(active);
}

void LightComponent::setCastShadows(bool castShadows)
{
    _light->setCastShadows(castShadows);
}

void LightComponent::refreshLight()
{
    _light->setType(static_cast<Ogre::Light::LightTypes>(_lightType));
    _light->setAttenuation(_attenuation.range, _attenuation.constant, _attenuation.linear,
                           _attenuation.quadratic);
    _light->setDiffuseColour(_diffuseColor.red, _diffuseColor.green, _diffuseColor.blue);
    _light->setSpecularColour(_specularColor.red, _specularColor.green, _specularColor.blue);

    _lightSceneNode->lookAt(vdk_render::RenderManager::vektorToOgre(*_direction), Ogre::Node::TS_WORLD);

    _light->setPowerScale(1.0f);

    if(_lightType == Ogre::Light::LightTypes::LT_SPOTLIGHT)
    {
        _light->setSpotlightRange(Ogre::Degree(_spotLightParams.innerAngle),
                                  Ogre::Degree(_spotLightParams.outerAngle),
                                  _spotLightParams.falloff);
    }
}

void LightComponent::onDestroy()
{
    if(_light)
    {
        std::cout << "deleting light...\n";
        _lightSceneNode->detachObject(_light);
        _lightSceneNode->getParentSceneNode()->removeAndDestroyChild(_lightSceneNode);
        vdk_render::RenderManager::getInstance()->getSceneManager()->destroyLight(_light);
        _light = nullptr;
        _lightSceneNode = nullptr;
        delete _direction;
        std::cout << "light deleted\n";
    }
}

void LightComponent::onEnable()
{
	_light->setVisible(true);
}

void LightComponent::onDisable()
{
    _light->setVisible(false);
}

} // namespace vdk_basic_components