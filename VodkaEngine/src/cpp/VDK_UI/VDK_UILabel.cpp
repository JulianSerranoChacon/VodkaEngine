#include "VDK_UILabel.h"
#include <Ogre.h>
#include <OgreOverlayElement.h>
#include <OgreOverlayManager.h>

namespace vdk_UI
{
vdk_Label::vdk_Label(std::string name, std::string mssg)
{
    el = Ogre::OverlayManager::getSingletonPtr()->createOverlayElement("TextArea", name);
    // Establecer el texto que aparecera en el boton
    el->setCaption(mssg);      
    el->setColour(Ogre::ColourValue(1.0f, 1.0f, 0.0f)); // Color amarillo
    //el->setParameter("font_name", "DejaVu/SerifCondensedItalic");
    //el->show();
}
} // namespace vdk_UI