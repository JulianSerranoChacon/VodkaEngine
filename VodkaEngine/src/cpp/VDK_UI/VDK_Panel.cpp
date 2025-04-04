#include "VDK_Panel.h"
#include <Ogre.h>
#include <OgreOverlayManager.h>
#include <OgreOverlay.h>
#include <OgreOverlayContainer.h>
#include <OgreTextureManager.h>
#include <OgreOverlaySystem.h> 

namespace vdk_UI
{
    VDK_Panel::VDK_Panel(std::string name)
{
    panel = static_cast<Ogre::OverlayContainer *>(
        Ogre::OverlayManager::getSingletonPtr()->createOverlayElement("Panel",name));

    
        panel->setMaterialName("Shrek");
    el = panel;
}
} // namespace vdk_UI
