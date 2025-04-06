#include "VDK_Button.h"
#include <Ogre.h>
#include <OgreOverlayManager.h>
#include <OgreOverlay.h>
#include <OgreOverlayContainer.h>
#include <OgreTextureManager.h>
#include <OgreOverlaySystem.h> 
#include <UIManager.h>

#include "../VDK_Input/InputManager.h"
#include "../VDK_Debug/DebugMain.h"

namespace vdk_UI
{
VDK_Button::VDK_Button(std::string name, std::string text,std::string font)
{
    cont = static_cast<Ogre::OverlayContainer *>(
        Ogre::OverlayManager::getSingletonPtr()->createOverlayElement("Panel", name));

    el = cont;
    
    _text = UIManager::getInstance()->createLabel(name + "textButton", text, font);    
    
    addChild(_text);    

    mouseUI = vdk_input::InputManager::getInstance()->getAction("UIMouseButton")->suscribe(std::bind(&VDK_Button::Prueba, this, std::placeholders::_1));
}

VDK_API void VDK_Button::Prueba(const vdk_input::Action::ActionContext &context)
{    
    if (std::get<bool>(context.pressed))
    {
        if(isMouseInBox(context.mouse.x, context.mouse.y))
        {
            vdk_debug::log("Coord Y: " + std::to_string(context.mouse.y));
            vdk_debug::log("Coord X: " + std::to_string(context.mouse.x));
        }        
    }
}


VDK_API void VDK_Button::setMaterialName(std::string name)
{
    cont->setMaterialName(name);
}


bool VDK_Button::isMouseInBox(float x, float y)
{
    bool aux = true;
    if(TAM_VENTANA_X != -1)
    {
        aux = x > cont->getLeft() * TAM_VENTANA_X &&
               x < (cont->getLeft() + cont->getWidth()) * TAM_VENTANA_X;
    }
    if(TAM_VENTANA_Y != -1 && aux)
    {
        aux = y > cont->getTop() * TAM_VENTANA_Y &&
              x < (cont->getTop() + cont->getHeight()) * TAM_VENTANA_Y;
    }

    return aux;
}
} // namespace vdk_UI