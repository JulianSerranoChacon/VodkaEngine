
#include "UI_Main.h"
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
//#include <OgreOverlaySystem.h> 
class OverlayManager;
//class OverlaySystem;



//class SceneManager;

namespace vdk_UI {


void helloUI() {

	std::cout << "Hello from UI module !!!\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n" << '\n';    	

	Ogre::OverlayContainer *panel;
	//Ogre::OverlayElement *panel;
	Ogre::OverlayContainer *imagen;
	//Ogre::OverlayElement *imagen;
        Ogre::Overlay *overlay;

		//*
        
		//panel = static_cast<Ogre::OverlayElement *>(Ogre::OverlayManager::getSingletonPtr()->createOverlayElement("Panel", "myPanel"));
        panel = static_cast<Ogre::OverlayContainer *> (Ogre::OverlayManager::getSingletonPtr()-> createOverlayElement("Panel", "myPanel"));
        //panel->SetMetricsMode(Ogre::GMM_PIXELS);
        panel->setPosition(0, 0);
        //panel->SetDimensions(700.0f, 700.0f);
        panel->setDimensions(0.1f, 0.1f);
        panel->show();

        Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create("NombreImagen", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
        material->getTechnique(0)->getPass(0)->createTextureUnitState("../dependencies/ogre/src/Samples/Media/materials/textures/Cookie2.png");

        
		imagen = static_cast<Ogre::OverlayContainer *> (Ogre::OverlayManager::getSingleton().createOverlayElement("Image", "myImage"));
        imagen->setMaterialName("NombreImagen", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
        imagen->setDimensions(1.0f, 1.0f);

        panel->addChild(imagen);


		overlay = Ogre::OverlayManager::getSingletonPtr()->create("myOverlay");
        overlay->add2D(panel);
        overlay->show();

        /*

        */
}

}

