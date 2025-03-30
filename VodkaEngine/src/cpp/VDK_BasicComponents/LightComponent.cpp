#include "LightComponent.h"

#include <iostream>

#include <OgreLight.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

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
    auto iterator = map.find("lightType");
    if(iterator != map.end())
    {
        std::string lightTyp = iterator->second.getCastedBasicValue<std::string>();

        if(lightTyp == "POINT")
            _lightType = Ogre::Light::LightTypes::LT_POINT;
        else if(lightTyp == "DIRECTIONAL")
            _lightType = Ogre::Light::LightTypes::LT_DIRECTIONAL;
        else if(lightTyp == "SPOT")
            _lightType = Ogre::Light::LightTypes::LT_SPOTLIGHT;
        else if(lightTyp == "RECT")
            _lightType = Ogre::Light::LightTypes::LT_RECTLIGHT;
        else
            std::cerr
                << "Error creando luz, valor de lightType no válido. Usando valor predeterminado."
                << std::endl;
    }

    else
        std::cerr << "Error creando luz, no hay valor de lightType. Usando valor predeterminado."
                  << std::endl;

    // Obtener la dirección de la luz
    iterator = map.find("direction");
    if(iterator != map.end())
    {
        const auto &directionMap = iterator->second.getMap().value(); // Obtener el mapa de campos
        _direction->setX(directionMap.at("x").getCastedBasicValue<float>());
        _direction->setY(directionMap.at("y").getCastedBasicValue<float>());
        _direction->setZ(directionMap.at("z").getCastedBasicValue<float>());
    } else
        std::cerr << "Error creando luz, no hay valor de direction. Usando valor predeterminado."
                  << std::endl;

    // Obtener el estado de la luz
    iterator = map.find("active");
    if(iterator != map.end())
        _active = iterator->second.getCastedBasicValue<bool>();
    else
        std::cerr << "Error creando luz, no hay valor de active. Usando valor predeterminado."
                  << std::endl;

    // Obtener el estado de las sombras
    iterator = map.find("castShadows");
    if(iterator != map.end())
        _castShadows = iterator->second.getCastedBasicValue<bool>();
    else
        std::cerr << "Error creando luz, no hay valor de castShadows. Usando valor predeterminado."
                  << std::endl;

    // Obtener la atenuación de la luz
    iterator = map.find("attenuation");
    if(iterator != map.end())
    {
        const auto &attenuationMap = iterator->second.getMap().value(); // Obtener el mapa de campos
        _attenuation.range = attenuationMap.at("range").getCastedBasicValue<float>();
        _attenuation.constant = attenuationMap.at("constant").getCastedBasicValue<float>();
        _attenuation.linear = attenuationMap.at("linear").getCastedBasicValue<float>();
        _attenuation.quadratic = attenuationMap.at("quadratic").getCastedBasicValue<float>();

    } else
        std::cerr << "Error creando luz, no hay valor de attenuation. Usando valor predeterminado."
                  << std::endl;

    // Obtener diffuseColor (struct RGBColor)
    iterator = map.find("diffuseColor");
    if(iterator != map.end())
    {
        const auto &colorMap = iterator->second.getMap().value(); // Obtener el mapa de campos
        _diffuseColor.red = colorMap.at("red").getCastedBasicValue<float>();
        _diffuseColor.green = colorMap.at("green").getCastedBasicValue<float>();
        _diffuseColor.blue = colorMap.at("blue").getCastedBasicValue<float>();
    } else
        std::cerr << "Error creando luz, no hay valor de diffuseColor. Usando valor predeterminado."
                  << std::endl;

    // Obtener specularColor (struct RGBColor)
    iterator = map.find("specularColor");
    if(iterator != map.end())
    {
        const auto &colorMap = iterator->second.getMap().value(); // Obtener el mapa de campos
        _specularColor.red = colorMap.at("red").getCastedBasicValue<float>();
        _specularColor.green = colorMap.at("green").getCastedBasicValue<float>();
        _specularColor.blue = colorMap.at("blue").getCastedBasicValue<float>();
    } else
        std::cerr
            << "Error creando luz, no hay valor de specularColor. Usando valor predeterminado."
            << std::endl;

    // Obtener parametros de spotlight (struct SpotLightParams). Solo si _lightType es LT_SPOTLIGHT

    if(_lightType == Ogre::Light::LightTypes::LT_SPOTLIGHT)
    {
        iterator = map.find("spotLightParams");
        if(iterator != map.end())
        {
            const auto &spotLightParamsMap =
                iterator->second.getMap().value(); // Obtener el mapa de campos
            _spotLightParams.innerAngle =
                spotLightParamsMap.at("innerAngle").getCastedBasicValue<float>();
            _spotLightParams.outerAngle =
                spotLightParamsMap.at("outerAngle").getCastedBasicValue<float>();
            _spotLightParams.falloff =
                spotLightParamsMap.at("falloff").getCastedBasicValue<float>();

        } else
            std::cerr << "Error creando luz, no hay valor de spotLightParams. Usando valor "
                         "predeterminado."
                      << std::endl;
    }

    // Obtener parametros de rectLight (struct RectLightParams). Solo si _lightType es LT_RECTANGLE

    if(_lightType == Ogre::Light::LightTypes::LT_RECTLIGHT)
    {
        iterator = map.find("rectLightParams");
        if(iterator != map.end())
        {
            const auto &rectLightParamsMap =
                iterator->second.getMap().value(); // Obtener el mapa de campos
            _rectLightParams.width = rectLightParamsMap.at("width").getCastedBasicValue<float>();
            _rectLightParams.height = rectLightParamsMap.at("height").getCastedBasicValue<float>();
        } else
            std::cerr << "Error creando luz, no hay valor de rectLightParams. Usando valor "
                         "predeterminado."
                      << std::endl;
    }

    refreshLight();

    _lightSceneNode = sceneManager->getRootSceneNode()->createChildSceneNode();
    _lightSceneNode->attachObject(_light);
    _lightSceneNode->setPosition(0, 0, 0);
}

void LightComponent::awake()
{
    _transform = getGameObject()->getComponent<vdk_EC::Transform>();
    _lightSceneNode->setPosition(_transform->getAbsolutePosition().toOgreVec());
}

void LightComponent::update()
{
    _lightSceneNode->setPosition(_transform->getAbsolutePosition().toOgreVec());
}



// Cambiar el tipo de luz
void LightComponent::setLightType(uint8_t lightType)
{
    _lightType = lightType;
    refreshLight();
}

// Cambiar el rango de la luz y los coeficientes de atenuacion
void LightComponent::setAttenuation(LightAttenuation attenuation)
{
    _attenuation = attenuation;
    refreshLight();
}

// Apuntar la luz a un punto
void LightComponent::pointAt(vdk_Utils::Vektor3 dir)
{
    _direction = new vdk_Utils::Vektor3(dir);
    refreshLight();
}

// Cambiar el color difuso de la luz
void LightComponent::setDiffuseColor(float red, float green, float blue)
{
    _diffuseColor = {red, green, blue};
    refreshLight();
}

// Cambiar el color especular de la luz
void LightComponent::setSpecularColor(float red, float green, float blue)
{
    _specularColor = {red, green, blue};
    refreshLight();
}

// Cambia parametros de la luz de tipo spotlight
void LightComponent::setSpotLightParams(float innerAngle, float outerAngle, float falloff)
{
    _spotLightParams = {innerAngle, outerAngle, falloff};
    refreshLight();
}

// Activar o desactivar la luz
void LightComponent::setActive(bool active)
{
    _light->setVisible(active);
}

// Activar o desactivar las sombras de la luz
void LightComponent::setCastShadows(bool castShadows)
{
    _light->setCastShadows(castShadows);
}

// Actualizar la luz con los parametros actuales
void LightComponent::refreshLight()
{
    _light->setType(static_cast<Ogre::Light::LightTypes>(_lightType));
    _light->setAttenuation(_attenuation.range, _attenuation.constant, _attenuation.linear,
                           _attenuation.quadratic);
    _light->setDiffuseColour(_diffuseColor.red, _diffuseColor.green, _diffuseColor.blue);
    _light->setSpecularColour(_specularColor.red, _specularColor.green, _specularColor.blue);
    _lightSceneNode->lookAt(_direction->toOgreVec(), Ogre::Node::TS_WORLD);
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
        _lightSceneNode->detachObject(_light);
        _lightSceneNode->getParentSceneNode()->removeAndDestroyChild(_lightSceneNode);
        _light = nullptr;
        _lightSceneNode = nullptr;
    }
}



} // namespace vdk_basic_components
