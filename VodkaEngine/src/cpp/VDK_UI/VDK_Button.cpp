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
VDK_Button::VDK_Button(std::string name, std::string text = "New Text")
{
    _panel = new VDK_Panel(name);
    _text = new vdk_Label(name + "textButton", text);
    _panel->addChild(_text);

//    vdk_UI::UIManager::
}

} // namespace vdk_UI