#include "UIManager.h"

#include <iostream>
#include "OgreSingleton.h"
#include "OgreOverlayManager.h"
#include "OgreOverlay.h"
#include "OgreMaterial.h"
#include "OgreMaterialManager.h"
#include <OgreOverlayContainer.h>
#include <OgreOverlayElement.h>
#include <OgreTechnique.h>
#include "OgreTextureManager.h"
#include <OgreOverlaySystem.h> 
#include "VDK_Panel.h"
#include "VDK_UILabel.h"

namespace vdk_UI
{
UIManager *UIManager::_instance = nullptr;

VDK_API void UIManager::init()
{
    if(_instance == nullptr)
    {
        _instance = new UIManager();

        /*
	Ogre::OverlayContainer *panel;

        // Ogre::OverlayElement *panel;
        Ogre::OverlayContainer *imagen;
        // Ogre::OverlayElement *imagen;
        Ogre::Overlay *overlay;

        overlay = Ogre::OverlayManager::getSingletonPtr()->create("myOverlay");
        //*

        // panel = static_cast<Ogre::OverlayElement
        // *>(Ogre::OverlayManager::getSingletonPtr()->createOverlayElement("Panel", "myPanel"));
        panel = static_cast<Ogre::OverlayContainer *>(
            Ogre::OverlayManager::getSingletonPtr()->createOverlayElement("Panel", "myPanel"));
        // panel->SetMetricsMode(Ogre::GMM_PIXELS);
        panel->setPosition(0, 0);
       // panel->SetDimensions(700.0f, 700.0f);
       panel->setDimensions(0.1f, 0.1f);
        // panel->show();

        // Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName("Ogre/try");

        // material->getTechnique(0)->getPass(0)->createTextureUnitState("./assets/renderResources/ogrelogo-small.jpg");

        // imagen = static_cast<Ogre::OverlayContainer *>
        // (Ogre::OverlayManager::getSingleton().createOverlayElement("Image", "myImage"));
        //      imagen->setMaterialName("NombreImagen");
        //      imagen->setDimensions(1.0f, 1.0f);

         panel->addChild(imagen);
        panel->setMaterialName("Shrek");

        overlay->add2D(panel);
        overlay->show();*/
        Ogre::Overlay *overlay;
        overlay = Ogre::OverlayManager::getSingletonPtr()->create("myOverlay");

        VDK_Panel* panel;
        panel = new VDK_Panel("panel");

        panel->setPosition(0.0, 0.0);
        panel->setDimensions(0.1f, 0.1f);
        panel->setMaterialName("Shrek");

        vdk_Label *label = new vdk_Label("texto", "Hola");

        label->setPosition(0, 0);
        label->setDimensions(1, 1);
        //label->setMaterialName("Shrek");

        panel->addChild(label);

        panel->registerInOverlay(overlay);
        overlay->show();
    }
}

VDK_API void UIManager::close()
{
   
}

VDK_API UIManager *UIManager::getInstance()
{
    return _instance;
}

VDK_API VDK_Panel *UIManager::createPanel(std::string name)
{
    VDK_Panel *panel;
    panel = new VDK_Panel(name);
    return panel;
}

VDK_API vdk_Label *UIManager::createLabel(std::string name, std::string mssg, std::string font)
{
    vdk_Label *label;
    
    label = new vdk_Label(name,mssg,font);
    return label;
}

} // namespace vdk_UI