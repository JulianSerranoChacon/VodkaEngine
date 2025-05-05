#include "VDK_UIContainer.h"
#include <OgreOverlay.h>
#include <OgreOverlayElement.h>
#include <OgreOverlayContainer.h>
#include "OgreOverlayManager.h"

namespace vdk_UI
{
    VDK_UIContainer::~VDK_UIContainer()
    {
        if (cont != elem && cont != nullptr) {
            Ogre::OverlayManager::getSingleton().destroyOverlayElement(cont);
            cont = nullptr;
        }            
    }
    void VDK_UIContainer::registerInOverlay(Ogre::Overlay *overlay)
{
    overlay->add2D(cont);
}

void VDK_UIContainer::addChild(VDK_UIElement* child)
{
    cont->addChild(child->elem);
}
} // namespace vdk_UI