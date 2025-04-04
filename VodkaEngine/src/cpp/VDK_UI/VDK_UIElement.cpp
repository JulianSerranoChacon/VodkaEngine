#include "VDK_UIElement.h"
#include <OgreOverlay.h>
#include <OgreOverlayElement.h>

namespace vdk_UI
{

void vdk_UI::VDK_UIElement::setPosition(float left, float top)
{
    el->setPosition(left, top);
}

void vdk_UI::VDK_UIElement::setDimensions(float widht, float height)
{
    el->setDimensions(widht, height);
}

void VDK_UIElement::show()
{
    el->show();
}

void VDK_UIElement::setMaterialName(std::string name)
{
    el->setMaterialName(name);
}
} // namespace vdk_UI
