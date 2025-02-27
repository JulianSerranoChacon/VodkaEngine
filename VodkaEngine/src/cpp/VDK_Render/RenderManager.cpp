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


#include <filesystem>
#include <iostream>

namespace vdk_render{
    
    //@brief Inicializa el render de Ogre
    VDK_API void RenderManager::InitRender()
    {
        Ogre::NameValuePairList params;

        std::cout << "\n\nRUTA: " << std::filesystem::current_path() << "\n\n";
        // root = Ogre::Root::getSingletonPtr();

        root = new Ogre::Root("../dependencies/ogre/plugins.cfg");

        // Muestra la ruta actual en consola
        std::cout << "RUTA: " << std::filesystem::current_path() << std::endl;

        // OPENGL3
        rs = root->getRenderSystemByName("OpenGL 3+ Rendering Subsystem");

        // Si no se encuentra openGL3, intentamos con D3D11
        if(!rs)
        {

            // intentamos con DIRECT3D11
            rs = root->getRenderSystemByName("Direct3D11 Rendering Subsystem");

            if(!rs)
            {
                std::cerr << "Error: Render System no encontrado" << std::endl;
            }
        }

        root->setRenderSystem(rs);
        root->initialise(false);

        params["FSAA"] = "4";     // Anti-aliasing
        params["vsync"] = "true"; // Sincronizacion vertical

        window = root->createRenderWindow("Mi Juego", 1280, 720, false, &params);
        if(!window)
        {
            std::cerr << "Error: No se pudo crear la ventana" << std::endl;
        }

        sManager = root->createSceneManager();

        



        // shaders
        Ogre::RTShader::ShaderGenerator::initialize();
        Ogre::RTShader::ShaderGenerator *shadergen = Ogre::RTShader::ShaderGenerator::getSingletonPtr();

        // Si no hay carpeta para los shaders, se crea (el método hace el check solo)
        std::filesystem::create_directories("../tmp/ShaderCache");
        shadergen->setShaderCachePath("../tmp/ShaderCache");
        shadergen->addSceneManager(sManager);
        
        



        // Listener para los shaders. Se encarga de resolver los shaders al no especificarlos
        SGTechniqueResolverListener *listener = new SGTechniqueResolverListener(shadergen);
        Ogre::MaterialManager::getSingleton().addListener(listener);

        initResourceGroups();
    }

    /**
     * @brief crea una escena, por ahora este metodo es una prueba y altamente refactorizable
     */
    VDK_API void RenderManager::setUpMockScene()
    {
        // la mayoria de esto esta documentado desde la pagina de tutoriales de ogree
        //  https://ogrecave.github.io/ogre/api/latest/setup.html
        //  muy recomendable

        // crear luz, movible a su propio metodo crearLuz
        Ogre::Light *light = sManager->createLight("MainLight");
        Ogre::SceneNode *lightNode = sManager->getRootSceneNode()->createChildSceneNode();
        lightNode->setPosition(10000, 10000, 10000);
        lightNode->attachObject(light);

        // crear camara, movible a su propio metodo crearCamara
        camNode = sManager->getRootSceneNode()->createChildSceneNode();
        camNode->setPosition(0, 0, 15);
        camNode->lookAt(Ogre::Vector3(0, 0, -1), Ogre::Node::TS_PARENT);
    

        // creamos la camara en si
        Ogre::Camera *cam = sManager->createCamera("myCam");
        cam->setNearClipDistance(5);
        cam->setAutoAspectRatio(true);
        cam->setFOVy(Ogre::Radian(Ogre::Degree(130)));
        camNode->attachObject(cam);

        // notificamos a la ventana para que renderize la camara
        window->addViewport(cam);

        // finally, a silly simbad, altamente movible a un script completamente diferente
        Ogre::Entity *ent = sManager->createEntity("ogrehead.mesh");
        Ogre::SceneNode *node = sManager->getRootSceneNode()->createChildSceneNode();
        node->attachObject(ent);
        node->scale(0.5, 0.5, 0.5);
        node->setPosition(60, 0, -30);

        //Test:crear unaa columnaa
        Ogre::Entity *ent1 = sManager->createEntity("athene.mesh");
        Ogre::SceneNode *node1 = sManager->getRootSceneNode()->createChildSceneNode();
        node1->attachObject(ent1);
        node1->setPosition(0, 0, -90);


        // Test: Crear un athene
        Ogre::Entity *ent2 = sManager->createEntity("fish.mesh");
        Ogre::SceneNode *node2 = sManager->getRootSceneNode()->createChildSceneNode();
        node2->attachObject(ent2);
        node2->scale(3, 3, 3);
        node2->setPosition(-60, 0, -30);

        
        
    }

    /**
     * @brief renderiza un único frame
     */
    VDK_API void RenderManager ::renderFrame()
    {
        root->renderOneFrame(); // Renderiza un frame
    }

    //@brief Destructor de RenderManager
    VDK_API RenderManager::~RenderManager()
    {
        camNode->destroyAllChildrenAndObjects();
        root->destroySceneManager(sManager);
        delete root;
    }

    //@brief Libera los recursos de Ogre
    VDK_API void RenderManager::free()
    {
        camNode->destroyAllChildrenAndObjects();
        root->destroySceneManager(sManager);
        delete root;
    }

/**
 * .
 * @brief Inicializa los grupos de recursos de ogre accediendo al resources.cfg
 *  situado en la carpeta dependencies/ogre
 */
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