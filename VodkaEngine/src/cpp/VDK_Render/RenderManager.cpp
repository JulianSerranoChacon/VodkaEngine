#include "RenderManager.h"

#include <OgreRoot.h>
#include <OgreRenderSystem.h>
#include <OgreRenderWindow.h>
#include <OgreConfigFile.h>
#include <OgreCommon.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreEntity.h>
#include <OgreShaderGenerator.h>
#include <OgreMaterialManager.h>
#include "OgreSGTechniqueResolverListener.h"
#include "RenderObject.h"

#include <filesystem>
#include <iostream>


namespace vdk_render{
    
    RenderManager *RenderManager::instance = nullptr;
    VDK_API void RenderManager::initRender()
    {
        Ogre::NameValuePairList params;

        std::cout << "\n\nRUTA: " << std::filesystem::current_path() << "\n\n";
        // root = Ogre::Root::getSingletonPtr();

        _root = new Ogre::Root("../dependencies/ogre/plugins.cfg");
       

        // Muestra la ruta actual en consola
        std::cout << "RUTA: " << std::filesystem::current_path() << std::endl;

        // OPENGL3
        _renderSystem = _root->getRenderSystemByName("OpenGL 3+ Rendering Subsystem");

        // Si no se encuentra openGL3, intentamos con D3D11
        if(!_renderSystem)
        {

            // intentamos con DIRECT3D11
            _renderSystem = _root->getRenderSystemByName("Direct3D11 Rendering Subsystem");

            if(!_renderSystem)
            {
                std::cerr << "Error: Render System no encontrado" << std::endl;
            }
        }

        _root->setRenderSystem(_renderSystem);
        _root->initialise(false);

        params["FSAA"] = "4";     // Anti-aliasing
        params["vsync"] = "true"; // Sincronizacion vertical

        // TEMP: pasa la ventana como parametro
        if(_windowHandle != nullptr)
        {
            params["externalWindowHandle"] = std::to_string((size_t)_windowHandle);
        }


        _window = _root->createRenderWindow("Mi Juego", 1280, 720, false, &params);
        if(!_window)
        {
            std::cerr << "Error: No se pudo crear la ventana" << std::endl;
        }

        _sceneManager = _root->createSceneManager();




        // shaders
        Ogre::RTShader::ShaderGenerator::initialize();
        Ogre::RTShader::ShaderGenerator *shadergen = Ogre::RTShader::ShaderGenerator::getSingletonPtr();

        // Si no hay carpeta para los shaders, se crea (el m�todo hace el check solo)
        std::filesystem::create_directories("../tmp/ShaderCache");
        shadergen->setShaderCachePath("../tmp/ShaderCache");
        shadergen->addSceneManager(_sceneManager);
        
        



        // Listener para los shaders. Se encarga de resolver los shaders al no especificarlos
        SGTechniqueResolverListener *listener = new SGTechniqueResolverListener(shadergen);
        Ogre::MaterialManager::getSingleton().addListener(listener);

        initResourceGroups();
    }

    VDK_API void RenderManager::initRenderFromWindow(vdk_render::windowInfo* winInfo)
    {
        Ogre::NameValuePairList params = winInfo->params;

        std::cout << "\n\nRUTA: " << std::filesystem::current_path() << "\n\n";
        // root = Ogre::Root::getSingletonPtr();

        _root = new Ogre::Root("../dependencies/ogre/plugins.cfg");

        // Muestra la ruta actual en consola
        std::cout << "RUTA: " << std::filesystem::current_path() << std::endl;

        // OPENGL3
        _renderSystem = _root->getRenderSystemByName("OpenGL 3+ Rendering Subsystem");

        // Si no se encuentra openGL3, intentamos con D3D11
        if(!_renderSystem)
        {

            // intentamos con DIRECT3D11
            _renderSystem = _root->getRenderSystemByName("Direct3D11 Rendering Subsystem");

            if(!_renderSystem)
            {
                std::cerr << "Error: Render System no encontrado" << std::endl;
            }
        }

        _root->setRenderSystem(_renderSystem);
        _root->initialise(false);

        _window = _root->createRenderWindow(winInfo->title, winInfo->width, winInfo->height, false, &params);
        if(!_window)
        {
            std::cerr << "Error: No se pudo crear la ventana" << std::endl;
        }

        _sceneManager = _root->createSceneManager();

        // shaders
        Ogre::RTShader::ShaderGenerator::initialize();
        Ogre::RTShader::ShaderGenerator *shadergen =
            Ogre::RTShader::ShaderGenerator::getSingletonPtr();

        // Si no hay carpeta para los shaders, se crea (el m�todo hace el check solo)
        std::filesystem::create_directories("../tmp/ShaderCache");
        shadergen->setShaderCachePath("../tmp/ShaderCache");
        shadergen->addSceneManager(_sceneManager);

        // Listener para los shaders. Se encarga de resolver los shaders al no especificarlos
        SGTechniqueResolverListener *listener = new SGTechniqueResolverListener(shadergen);
        Ogre::MaterialManager::getSingleton().addListener(listener);

        initResourceGroups();
    }


    VDK_API void RenderManager::setUpMockScene()
    {
        // la mayoria de esto esta documentado desde la pagina de tutoriales de ogree
        //  https://ogrecave.github.io/ogre/api/latest/setup.html
        //  muy recomendable

        // crear luz, movible a su propio metodo crearLuz
        Ogre::Light *light = _sceneManager->createLight("MainLight");
        Ogre::SceneNode *lightNode = _sceneManager->getRootSceneNode()->createChildSceneNode();
        lightNode->setPosition(10000, 10000, 10000);
        lightNode->attachObject(light);

        // crear camara, movible a su propio metodo crearCamara
        _camNode = _sceneManager->getRootSceneNode()->createChildSceneNode();
        _camNode->setPosition(0, 0, 15);
        _camNode->lookAt(Ogre::Vector3(0, 0, -1), Ogre::Node::TS_PARENT);
    

        // creamos la camara en si
        Ogre::Camera *cam = _sceneManager->createCamera("myCam");
        cam->setNearClipDistance(5);
        cam->setAutoAspectRatio(true);
        cam->setFOVy(Ogre::Radian(Ogre::Degree(130)));
        _camNode->attachObject(cam);

        // notificamos a la ventana para que renderize la camara
        _window->addViewport(cam);


        //IMPORTANTE estos punteros no los controlamos xq en el delete de rendermanager se hace clear scene PERO
        //en situaciones normales tenemos q controlarlos.

        // finally, a silly simbad, altamente movible a un script completamente diferente
        RenderObject* ogro = new RenderObject("Sinbad.mesh");
        ogro->setPos(0, 0, 0);
        ogro->setScale(2, 2, 2);

        //Test:crear una athene
        RenderObject *athene = new RenderObject("athene.mesh");
        athene->setPos(0, 0, -90);


        // Test: Crear un pez
        RenderObject* fish = new RenderObject("fish.mesh");
        fish->setScale(3, 3, 3);
        fish->setPos(-60, 0, -30);

        
        
    }


    VDK_API void RenderManager ::renderFrame()
    {
        _root->renderOneFrame(); // Renderiza un frame
    }

    VDK_API RenderManager::~RenderManager()
    {
        free();
    }

    VDK_API void RenderManager::free()
    {
        //si root es nullptr suponemos que hemos liberado ya la memoria y no hace falta liberar nada
        if (_root == nullptr) return;
        _camNode->destroyAllChildrenAndObjects();
        _root->destroySceneManager(_sceneManager);
        delete _root;
        _root = nullptr;
    }

    VDK_API void RenderManager::changeWindowSize(int width, int height)
    {
        _window->resize(width, height);
    }

    VDK_API void RenderManager::moveWindowTo(int pos_x, int pos_y)
    {
        _window->reposition(pos_x, pos_y);
    }

    VDK_API void RenderManager::setFullScreen(bool fullScreen, int width, int height)
    {
        if(width == -1 || height == -1)
        {
            width = _window->getWidth();
            height = _window->getHeight();
        }
        _window->setFullscreen(fullScreen, width, height);
    }

    
    /*VDK_API void RenderManager::setWindowIdentifier(void* identifier)
    {
        _windowIdentifier = identifier;
    }*/

    VDK_API void RenderManager::initResourceGroups()
    {

        Ogre::ConfigFile cf;
        cf.load("../dependencies/ogre/resources.cfg");

        Ogre::String section, type, route;
        for(const auto &secIt : cf.getSettingsBySection())
        {
            section = secIt.first;

            for(auto &setting : secIt.second)
            {
                type = setting.first;   // FileSystem o Zip
                route = setting.second; // Ruta de la carpeta o archivo .zip

                Ogre::ResourceGroupManager::getSingleton().addResourceLocation(route, type, section);
            }
        }

        // Inicializar los recursos
        Ogre::ResourceGroupManager::getSingleton().initialiseAllResourceGroups();
    }




}