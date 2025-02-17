#include "RenderMain.h"

#include <filesystem>
#include <iostream>

#include <OgreRoot.h>
#include <OgreRenderSystem.h>
#include <OgreRenderWindow.h>
#include <OgreConfigFile.h>

namespace vdk_render {

/** 
* 
* @brief resumen
* 
*/
void helloRender() {
    try {
        std::cout << "Hello from render module !!!" << '\n';

        Ogre::Root* root = Ogre::Root::getSingletonPtr(); /**< Root de Ogre */
        root = new Ogre::Root("plugins.cfg");
        root->loadPlugin("RenderSystem_Direct3D11");

        Ogre::RenderSystem* rs = root->getRenderSystemByName("Direct3D11 Rendering Subsystem");
        if (!rs) {
            std::cerr << "Error: Render System no encontrado" << std::endl;
        }
        root->setRenderSystem(rs);
        root->initialise(false);

        Ogre::NameValuePairList params;
        params["FSAA"] = "4"; // Anti-aliasing
        params["vsync"] = "true"; // Sincronización vertical

        Ogre::RenderWindow* window = root->createRenderWindow("Mi Juego", 1280, 720, false, &params);
        if (!window) {
            std::cerr << "Error: No se pudo crear la ventana" << std::endl;
        }

        // Loop de renderizado
        while (!window->isClosed()) {
            //Ogre::WindowEventUtilities::messagePump(); // Maneja eventos
            root->renderOneFrame(); // Renderiza un frame
        }

        delete root;  // Limpieza
    }
    catch (const Ogre::Exception& e) {
        std::cerr << "Ogre Exception: " << e.getFullDescription() << std::endl;
    }
}
}