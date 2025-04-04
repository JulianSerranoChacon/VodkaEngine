#include "VDK_UIElement.h"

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
} // namespace vdk_UI
