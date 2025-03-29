
#include "UI_Main.h"
#include <iostream>
#include "OgreSingleton.h"
#include "OgreOverlayManager.h"
//#include <OgreOverlaySystem.h> 
class OverlayManager;
//class OverlaySystem;



//class SceneManager;

namespace vdk_UI {


void helloUI() {

	std::cout << "Hello from UI module !!!" << '\n';    	

	Ogre::OverlayElement *panel;
        Ogre::Overlay *overlay;


		//Ogre::OverlaySystem* mOverlaySystem = new Ogre::OverlaySystem();
		//panel = static_cast<Ogre::OverlayElement *>(Ogre::OverlayManager::getSingletonPtr()->createOverlayElement("Panel", "myPanel"));

	//Ogre::OverlayManager *mOverlay = &(Ogre::OverlayManager::getSingleton());
        //Ogre::OverlayManager *mOverlay = new Ogre::OverlayManager();
        int i = 0;
        /*
		mOverlay = mOverlay.getSingletonPtr();    //Línea 82 RendererManager.cpp    Ogre::RTShader::ShaderGenerator *shadergen = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
		OverlayManager::getSingletonPtr()._restoreManualHardwareResources();	//Opcion 2
        SceneManager::createOverlay();		//Opcion 3    No estoy seguro siquiera de si este método existe :|
		
		mOverlay.createOverlayElement(const String& typeName, const String& instanceName, bool);

		//Hacer subclases de OverlayElement?		

		*/        
	//mOverlay->createOverlayElement("Panel", "myNewPanel2");
	//Ogre::OverlayManager::getSingleton().createOverlayElement("Panel", "myNewPanel");    //Este método debería funcionar, pero salta un error del tamaño de una casa
        //Ogre::Overlay *a = Ogre::OverlayManager::getSingleton().getByName("myNsddshjewPanel");
        /*
		if(Ogre::OverlayManager::getSingleton().hasOverlayElement("myNewPanel"))            
        {            
            std::cout << "a\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n" << '\n';   
		}
		*/
}

}

