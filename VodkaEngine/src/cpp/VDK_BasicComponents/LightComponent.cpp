#include "LightComponent.h"

#include <OgreLight.h>

#include <OgreSceneNode.h>

namespace vdk_basic_components
{
LightComponent::LightComponent()
{
    refreshLight();
}

/*
LightComponent::LightComponent(Ogre::LightTypes lightType, LightAttenuation attenuation)
{
}
*/

LightComponent::~LightComponent()
{
}


void LightComponent::refreshLight()
{

}

} // namespace vdk_basic_components
