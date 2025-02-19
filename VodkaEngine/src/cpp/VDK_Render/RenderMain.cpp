#include <OgreRoot.h>
#include <OgreRenderSystem.h>
#include <OgreRenderWindow.h>
#include <OgreConfigFile.h>
#include <OgreCommon.h>

#include "RenderMain.h"

#include <filesystem>
#include <iostream>

namespace vdk_render {

    /**
    * @brief prueba de la inicialización del múdulo de Render
    */
    VDK_API void helloRender() {
        try {
            std::cout << "Hello from render module !!!" << '\n';
            renderModule* rModule = new renderModule();
            rModule->initRender();

            // Loop de renderizado
            while (!(rModule->getWindow()->isClosed())) {
                //Ogre::WindowEventUtilities::messagePump(); // Maneja eventos
                rModule->renderFrame();
            }

            delete rModule;  // Limpieza
        }
        catch (const Ogre::Exception& e) {
            std::cerr << "Ogre Exception: " << e.getFullDescription() << std::endl;
        }
    }

    /**
    * @brief inicializa el módulo de renderizado
    */
    VDK_API void renderModule ::initRender()
    {
        Ogre::NameValuePairList params;


        root = Ogre::Root::getSingletonPtr();
        root = new Ogre::Root("plugins.cfg");
        root->loadPlugin("RenderSystem_Direct3D11");

        rs = root->getRenderSystemByName("Direct3D11 Rendering Subsystem");

        if (!rs) {
            std::cerr << "Error: Render System no encontrado" << std::endl;
        }
        root->setRenderSystem(rs);
        root->initialise(false);

        
        params["FSAA"] = "4"; // Anti-aliasing
        params["vsync"] = "true"; // Sincronización vertical

        window = root->createRenderWindow("Mi Juego", 1280, 720, false, &params);
        if (!window) {
            std::cerr << "Error: No se pudo crear la ventana" << std::endl;
        }
    }

    /**
    * @brief renderiza un único frame
    */
    VDK_API void renderModule ::renderFrame()
    {
        root->renderOneFrame(); // Renderiza un frame
    }

    VDK_API Ogre::RenderWindow* renderModule::getWindow()
    {
        return window;
    }

    renderModule::~renderModule()
    {
        delete root;
    }

    


}