#include "VDK_Panel.h"
#include <Ogre.h>
#include <OgreOverlayManager.h>
#include <OgreOverlay.h>
#include <OgreOverlayContainer.h>
#include <OgreTextureManager.h>
#include <OgreOverlaySystem.h> 
#include <OgreOverlayElement.h>

namespace vdk_UI
{
VDK_Panel::VDK_Panel(std::string name)
{
    cont = static_cast<Ogre::OverlayContainer *>(
        Ogre::OverlayManager::getSingletonPtr()->createOverlayElement("Panel", name));
    elem = cont;
}
} // namespace vdk_UI
