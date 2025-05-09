#include "VDK_UIElement.h"
#include <OgreOverlayElement.h>
#include "OgreOverlayManager.h"
#include "VdkException.h"
#include "assert.h"

namespace vdk_UI
{
    VDK_UIElement::~VDK_UIElement()
    {
        if (elem != nullptr)
        {
            Ogre::OverlayManager::getSingleton().destroyOverlayElement(elem);
            elem = nullptr;
        }
    }
    void vdk_UI::VDK_UIElement::setPosition(float left, float top)
{
    elem->setPosition(left, top);
}

void vdk_UI::VDK_UIElement::setDimensions(float widht, float height)
{
    assert(widht >= 0 && height >= 0 && "Las dimensiones del boton deben ser de valor positivas");
    if (widht < 0 || height < 0) {
        throw vdk_Utils::VdkException("Las dimensiones del boton deben ser de valor positivas");
    }
    elem->setDimensions(widht, height);
}

VDK_API float VDK_UIElement::getHeight()
{
    return elem->getHeight();
}

VDK_API float VDK_UIElement::getWidth()
{
    return elem->getWidth();
}

VDK_API float VDK_UIElement::getLeft()
{
    return elem->getLeft();
}

VDK_API float VDK_UIElement::getTop()
{
    return elem->getTop();
}

void VDK_UIElement::show()
{
    elem->show();
}

void VDK_UIElement::setMaterialName(std::string name)
{
    //TODO: try catch
    try {
        elem->setMaterialName(name);
    }
    catch (Ogre::Exception e) {
        throw vdk_Utils::VdkException(e.getDescription().c_str());
    }
}
VDK_API void VDK_UIElement::hide()
{
    elem->hide();
}
} // namespace vdk_UI
