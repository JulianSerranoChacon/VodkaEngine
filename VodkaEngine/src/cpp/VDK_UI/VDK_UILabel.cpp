#include "VDK_UILabel.h"
#include <Ogre.h>
#include <OgreOverlayElement.h>
#include <OgreOverlayManager.h>
#include <OgreTextAreaOverlayElement.h>
namespace vdk_UI
{
vdk_Label::vdk_Label(std::string name, std::string mssg, std::string font = "SerifCondensedItalic")
    : _mssg(mssg)
{


    el = Ogre::OverlayManager::getSingletonPtr()->createOverlayElement("TextArea", name);
    // Establecer el texto que aparecera en el boton
    el->setCaption(mssg);      
    el->setColour(Ogre::ColourValue(1.0f, 1.0f, 0.0f)); // Color amarillo
    static_cast<Ogre::TextAreaOverlayElement *>(el)->setFontName(font);
    //el->show();
}

VDK_API void vdk_Label::setMssg(std::string mssg)
{
    _mssg = mssg;
    el->setCaption(mssg);
}

VDK_API void vdk_Label::setFont(std::string font)
{
    static_cast<Ogre::TextAreaOverlayElement *>(el)->setFontName(font);
}
} // namespace vdk_UI