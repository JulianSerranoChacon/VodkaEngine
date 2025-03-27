
#include "UI_Main.h"
#include <iostream>
#include "OgreSingleton.h"
#include "OgreOverlayManager.h"
class OverlayManager;
//class SceneManager;

namespace vdk_UI {


void helloUI() {

	std::cout << "Hello from UI module !!!" << '\n';    	
	OverlayManager *mOverlay;
        /*
		mOverlay = mOverlay.getSingletonPtr();    //Línea 82 RendererManager.cpp    Ogre::RTShader::ShaderGenerator *shadergen = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
		OverlayManager::getSingletonPtr()._restoreManualHardwareResources();	//Opcion 2
        SceneManager::createOverlay();		//Opcion 3    No estoy seguro siquiera de si este método existe :|
		
		mOverlay.createOverlayElement(const String& typeName, const String& instanceName, bool);

		//Hacer subclases de OverlayElement?		

		*/

        //Ogre::OverlayManager::getSingleton().createOverlayElement("Panel", "myNewPanel");    //Este método debería funcionar, pero salta un error del tamaño de una casa
	
}

}

