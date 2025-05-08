#include "VDK_Panel.h"
#include <Ogre.h>
#include <OgreOverlayManager.h>
#include <OgreOverlay.h>
#include <OgreOverlayContainer.h>
#include <OgreTextureManager.h>
#include <OgreOverlaySystem.h> 
#include <OgreOverlayElement.h>

#include "VdkException.h"

namespace vdk_UI
{
VDK_Panel::VDK_Panel(std::string name)
{
    if (Ogre::OverlayManager::getSingletonPtr()->hasOverlayElement(name)) {
        throw vdk_Utils::VdkException( "No se puede crear un objeto de UI con un nombre ya existente" );
    }

    cont = static_cast<Ogre::OverlayContainer *>(
        Ogre::OverlayManager::getSingletonPtr()->createOverlayElement("Panel", name));
    elem = cont;
}
} // namespace vdk_UI
