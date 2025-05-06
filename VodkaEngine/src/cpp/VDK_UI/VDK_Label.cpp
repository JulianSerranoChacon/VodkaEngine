#include "VDK_Label.h"
#include <Ogre.h>
#include <OgreOverlayElement.h>
#include <OgreOverlayManager.h>
#include <OgreTextAreaOverlayElement.h>
namespace vdk_UI
{
VDK_Label::VDK_Label(std::string name, std::string mssg, std::string font)
    : _mssg(mssg)
{


    elem = Ogre::OverlayManager::getSingletonPtr()->createOverlayElement("TextArea", name);
    // Establecer el texto que aparecera en el boton
    elem->setCaption(mssg);
    elem->setColour(Ogre::ColourValue(1.0f, 1.0f, 0.0f)); // Color amarillo
    static_cast<Ogre::TextAreaOverlayElement *>(elem)->setFontName(font);
    //elem->show();
}

VDK_API void VDK_Label::setMssg(std::string mssg)
{
    _mssg = mssg;
    elem->setCaption(mssg);
}

VDK_API void VDK_Label::setFont(std::string font)
{
    if (font == "") font = "SerifCondensedItalic";
    static_cast<Ogre::TextAreaOverlayElement *>(elem)->setFontName(font);
}
} // namespace vdk_UI