#include "LightComponent.h"

#include <OgreLight.h>

#include <OgreSceneNode.h>

#include "VDK_Utils/Vektor.h"

namespace vdk_basic_components
{

// Crear una luz por defecto
LightComponent::LightComponent()
{
    refreshLight();
}

// Crear una luz con parametros
LightComponent::LightComponent(Ogre::LightTypes lightType, LightAttenuation attenuation)
{

    _lightType = lightType;
    _attenuation = attenuation;
    refreshLight();
}

// Destructor
LightComponent::~LightComponent()
{
    if(_light)
    {
        _lightSceneNode->detachObject(_light);
        _lightSceneNode->getParentSceneNode()->removeAndDestroyChild(_lightSceneNode);
        _light = nullptr;
        _lightSceneNode = nullptr;
    }
}


    // Cambiar el tipo de luz
void LightComponent::setLightType(Ogre::LightTypes lightType)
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
void LightComponent::pointAt(vdk_Utils::Vektor3 pos)
{
    _lightSceneNode->lookAt(Ogre::Vector3(pos.getX(), pos.getY(), pos.getZ()),
                            Ogre::Node::TS_WORLD);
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

}

} // namespace vdk_basic_components
