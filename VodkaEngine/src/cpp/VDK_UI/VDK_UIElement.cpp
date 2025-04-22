#include "VDK_UIElement.h"
#include <OgreOverlay.h>
#include <OgreOverlayElement.h>

namespace vdk_UI
{
    VDK_UIElement::~VDK_UIElement()
    {
        //delete el;
    }
    void vdk_UI::VDK_UIElement::setPosition(float left, float top)
{
    el->setPosition(left, top);
}

void vdk_UI::VDK_UIElement::setDimensions(float widht, float height)
{
    el->setDimensions(widht, height);
}

VDK_API float VDK_UIElement::getHeight()
{
    return el->getHeight();
}

VDK_API float VDK_UIElement::getWidth()
{
    return el->getWidth();
}

VDK_API float VDK_UIElement::getLeft()
{
    return el->getLeft();
}

VDK_API float VDK_UIElement::getTop()
{
    return el->getTop();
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
