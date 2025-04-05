#include "VDK_Button.h"
#include <Ogre.h>
#include <OgreOverlayManager.h>
#include <OgreOverlay.h>
#include <OgreOverlayContainer.h>
#include <OgreTextureManager.h>
#include <OgreOverlaySystem.h> 
#include <UIManager.h>

namespace vdk_UI
{
VDK_Button::VDK_Button(std::string name, std::string text,std::string font)
{
    cont = static_cast<Ogre::OverlayContainer *>(
        Ogre::OverlayManager::getSingletonPtr()->createOverlayElement("Panel", name));

    el = cont;

    _buttonBackground = UIManager::getInstance()->createPanel(name + "backgroundButton");
    _text = UIManager::getInstance()->createLabel(name + "textButton", text, font);
    vdk_UI::UIManager::getInstance()->addButton(this);

    addChild(_buttonBackground);
    addChild(_text);
}

VDK_API void VDK_Button::setMaterialName(std::string name)
{
    _buttonBackground->setMaterialName(name);
}

} // namespace vdk_UI