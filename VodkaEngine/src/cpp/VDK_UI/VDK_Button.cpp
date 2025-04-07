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
        auto callback = [this, context]() {
            if(isMouseInBox(context.mouse.x,0 /*context.mouse.y*/))
            {
                //vdk_debug::log("Coord Y: " + std::to_string(context.mouse.y));
                vdk_debug::log("Coord X: " + std::to_string(context.mouse.x));
            };
        };
        registerCallback(callback);        
    } else if(!std::get<bool>(context.pressed))
    {
        OnClick();
    }
}

VDK_API std::list<CallbackClickeable>::iterator VDK_Button::registerCallback(const CallbackClickeable &callback)
{
    _callbacksList.push_back(callback);
    return _callbacksList.end()--;
}

VDK_API void VDK_Button::deRegisterCallback(std::list<CallbackClickeable>::iterator callbackIt)
{
    _callbacksList.erase(callbackIt);
}

VDK_API void VDK_Button::OnClick()
{
    for(CallbackClickeable c : _callbacksList)
        c();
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