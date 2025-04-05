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
    _panel = new VDK_Panel(name);
    _text = new VDK_Label(name + "textButton", text, font);
    _panel->addChild(_text);
    vdk_UI::UIManager::getInstance()->addButton(this);
}

} // namespace vdk_UI