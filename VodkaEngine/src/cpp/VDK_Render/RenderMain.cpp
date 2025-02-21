#include <OgreRoot.h>
#include <OgreRenderSystem.h>
#include <OgreRenderWindow.h>
#include <OgreConfigFile.h>
#include <OgreCommon.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreEntity.h>
//#include <OgreRTShaderSystem.h>

#include "RenderMain.h"

#include <filesystem>
#include <iostream>

namespace vdk_render {

    /**
    * @brief prueba de la inicialización del modulo de Render
    */
    VDK_API void helloRender() {
        try {
            std::cout << "Hello from render module !!!" << '\n';
            renderModule* rModule = new renderModule();
            rModule->initRender();
            rModule->setUpMockScene();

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
    * @brief inicializaliza el modulo de renderizado, asignando todos los atributos
    * y creando el sceneManager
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
        params["vsync"] = "true"; // Sincronizacion vertical

        window = root->createRenderWindow("Mi Juego", 1280, 720, false, &params);
        if (!window) {
            std::cerr << "Error: No se pudo crear la ventana" << std::endl;
        }

        sManager = root->createSceneManager();

        //shaders
        /*Ogre::RTShader::ShaderGenerator* shadergen = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
        shadergen->addSceneManager(sManager);*/
    }

    /**
    * @brief crea una escena, por ahora este metodo es una prueba y altamente refactorizable
    */
    VDK_API void renderModule::setUpMockScene()
    {
        //la mayoria de esto esta documentado desde la pagina de tutoriales de ogree
        // https://ogrecave.github.io/ogre/api/latest/setup.html
        // muy recomendable
        


        //crear luz, movible a su propio metodo crearLuz
        Ogre::Light* light = sManager->createLight("MainLight");
        Ogre::SceneNode* lightNode = sManager->getRootSceneNode()->createChildSceneNode();
        lightNode->setPosition(0, 10, 15);
        lightNode->attachObject(light);


        //crear camara, movible a su propio metodo crearCamara
        camNode = sManager->getRootSceneNode()->createChildSceneNode();
        camNode->setPosition(0, 0, 15);
        camNode->lookAt(Ogre::Vector3(0, 0, -1), Ogre::Node::TS_PARENT);

        // creamos la camara en si
        Ogre::Camera* cam = sManager->createCamera("myCam");
        cam->setNearClipDistance(5);
        cam->setAutoAspectRatio(true);
        camNode->attachObject(cam);
        //notificamos a la ventana al vez
        window->addViewport(cam);


        //ugly as hell, just to be able to add the fucking ogrehead
        Ogre::ResourceGroupManager::getSingleton().addResourceLocation(
            "../../dependencies/ogre/Samples/Media/models",
            "FileSystem", "General");
        Ogre::ResourceGroupManager::getSingleton().addResourceLocation(
            "../../dependencies/ogre/Samples/Media/materials/textures",
            "FileSystem", "General");
        Ogre::ResourceGroupManager::getSingleton().addResourceLocation(
            "../../dependencies/ogre/Samples/Media/materials/scripts",
            "FileSystem", "General");

        Ogre::ResourceGroupManager::getSingleton().initialiseAllResourceGroups();
        //finally, a silly simbad, altamente movible a un script completamente diferente
        Ogre::Entity* ent = sManager->createEntity("ogrehead.mesh");
        Ogre::SceneNode* node = sManager->getRootSceneNode()->createChildSceneNode();
        node->attachObject(ent);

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
        camNode->destroyAllChildrenAndObjects();
        root->destroySceneManager(sManager);
        delete root;
    }

    


}