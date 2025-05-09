#include "VDK_Button.h"
#include <Ogre.h>
#include <OgreOverlayManager.h>
#include <OgreOverlayContainer.h>
#include <OgreOverlayElement.h>
#include <UIManager.h>

#include "VdkException.h"
#include "DebugMain.h"

namespace vdk_UI
{
VDK_Button::VDK_Button(std::string name, std::string text,std::string font)//: _isPressed(false)
{
    cont = static_cast<Ogre::OverlayContainer *>(
        Ogre::OverlayManager::getSingletonPtr()->createOverlayElement("Panel", name));

    elem = cont;
    
    _text = UIManager::getInstance()->createLabel(name + "textButton", text, font);    
    
    addChild(_text);    
    //bindInputActionToFunc("UIMouseButton", &VDK_Button::Prueba, this);
    CenterText();
}

VDK_Button::~VDK_Button()
{    
    delete _text;
    _callbacksClickEnterList.clear();
    _callbacksClickExitList.clear();
}

/*
* VDK_API void VDK_Button::Prueba(const vdk_input::Action::ActionContext &context)
{    
    if (std::get<bool>(context.pressed))
    {
        /*
        auto callback = [this, context]() {
            if(isMouseInBox(context.mouse.x,0 //context.mouse.y
            ))
            {
                //vdk_debug::log("Coord Y: " + std::to_string(context.mouse.y));
                vdk_debug::log("Coord X: " + std::to_string(context.mouse.x));
            };
        };
        registerOnClickEnterCallback(callback);      //
}
 else
     if (!std::get<bool>(context.pressed))
     {
         OnClickEnter();
     }
}
*/

VDK_API std::list<CallbackClickeable>::iterator VDK_Button::registerOnClickEnterCallback(const CallbackClickeable &callback)
{
    _callbacksClickEnterList.push_back(callback);
    return _callbacksClickEnterList.end()--;
}

VDK_API void VDK_Button::deRegisterOnClickEnterCallback(std::list<CallbackClickeable>::iterator callbackIt)
{
    _callbacksClickEnterList.erase(callbackIt);
}

VDK_API void VDK_Button::OnClickEnter()
{
    for (CallbackClickeable c : _callbacksClickEnterList)
        c();
}

VDK_API std::list<CallbackClickeable>::iterator VDK_Button::registerOnClickExitCallback(const CallbackClickeable& callback)
{
    _callbacksClickExitList.push_back(callback);
    return _callbacksClickExitList.end()--;
}

VDK_API void VDK_Button::deRegisterOnClickExitCallback(std::list<CallbackClickeable>::iterator callbackIt)
{
    _callbacksClickExitList.erase(callbackIt);
}

VDK_API void VDK_Button::OnClickExit()
{
    //_isPressed = false;

    for (CallbackClickeable c : _callbacksClickExitList)
        c();
}

VDK_API void VDK_Button::CenterText()
{
    float hT = _text->getHeight();    
    float wT = _text->getWidth();
    float h = getHeight();
    float w = getWidth();
    float posTextX = (w-wT)/2.0f;
    float posTextY = (h-hT)/2.0f;
    _text->setPosition(posTextX,posTextY);
}


VDK_API void VDK_Button::setMaterialName(std::string name)
{
    try {
        cont->setMaterialName(name);
    }
    catch (Ogre::Exception e) {
        throw vdk_Utils::VdkException(e.getDescription().c_str());
    }
}


VDK_API bool VDK_Button::isMouseInBox(float x, float y)
{
    bool aux = true;
    aux = x > cont->getLeft() * UIManager::getInstance()->getWindowWidth() &&
        x < (cont->getLeft() + cont->getWidth()) * UIManager::getInstance()->getWindowWidth();
    if(aux)
    {
        aux = y > cont->getTop() * UIManager::getInstance()->getWindowHeight() &&
              y < (cont->getTop() + cont->getHeight()) * UIManager::getInstance()->getWindowHeight();
    }
        
    return aux;
}
} // namespace vdk_UI