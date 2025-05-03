#include "VDK_UIContainer.h"
#include <OgreOverlay.h>
#include <OgreOverlayContainer.h>

namespace vdk_UI
{
    VDK_UIContainer::~VDK_UIContainer()
    {
        //delete cont;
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