#include "VDK_Label.h"
#include <Ogre.h>
#include <OgreOverlayElement.h>
#include <OgreOverlayManager.h>
#include <OgreTextAreaOverlayElement.h>
#include "VdkException.h"
namespace vdk_UI
{
VDK_Label::VDK_Label(std::string name, std::string mssg, std::string font)
    : _mssg(mssg)
{


    elem = Ogre::OverlayManager::getSingletonPtr()->createOverlayElement("TextArea", name);
    // Establecer el texto que aparecera en el boton
    elem->setCaption(mssg);
    elem->setColour(Ogre::ColourValue(1.0f, 1.0f, 0.0f)); // Color amarillo
    setFont(font);
    //elem->show();
}

VDK_API void VDK_Label::setMssg(std::string mssg)
{
    _mssg = mssg;
    elem->setCaption(mssg);
    elem->setParameter("char_height", "0.04");
}

VDK_API void VDK_Label::setFont(std::string font)
{
    if (font == "") font = "SerifCondensedItalic";
    try {
        static_cast<Ogre::TextAreaOverlayElement *>(elem)->setFontName(font);
    }
    catch (Ogre::Exception e) {
        throw vdk_Utils::VdkException( e.getDescription().c_str());
    }
}
} // namespace vdk_UI