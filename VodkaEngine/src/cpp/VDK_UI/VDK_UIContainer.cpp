#include "VDK_UIContainer.h"
#include <OgreOverlay.h>

namespace vdk_UI
{
void VDK_UIContainer::registerInOverlay(Ogre::Overlay *overlay)
{
    overlay->add2D(cont);
}
} // namespace vdk_UI