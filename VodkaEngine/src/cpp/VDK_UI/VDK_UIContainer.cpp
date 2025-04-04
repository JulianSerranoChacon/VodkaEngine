#include "VDK_UIContainer.h"
#include <OgreOverlay.h>
#include <OgreOverlayContainer.h>

namespace vdk_UI
{
void VDK_UIContainer::registerInOverlay(Ogre::Overlay *overlay)
{
    overlay->add2D(cont);
}

void VDK_UIContainer::addChild(VDK_UIElement* child)
{
    cont->addChild(child->el);
}
} // namespace vdk_UI