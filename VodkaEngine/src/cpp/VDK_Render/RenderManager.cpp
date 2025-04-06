#include "RenderManager.h"

#include <filesystem>
#include <iostream>
#include <vector>

#include "OgreSGTechniqueResolverListener.h"
#include <OgreCommon.h>
#include <OgreConfigFile.h>
#include <OgreEntity.h>
#include <OgreMaterialManager.h>
#include <OgreRenderSystem.h>
#include <OgreRenderWindow.h>
#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreShaderGenerator.h>
#include <OgreOverlaySystem.h> 

#include "Window.h"
// #include "RenderObject.h"
// #include "GameObject.h"
#include "DebugMain.h"
#include <SDL.h>
#include <SDL_syswm.h>
#include "DebugMain.h"

namespace vdk_render
{

VDK_API RenderManager *RenderManager::instance = nullptr;

VDK_API RenderManager *RenderManager::getInstance()
{
    return instance;
}

VDK_API void RenderManager::init()
{
    if(instance == nullptr)
    {
        instance = new RenderManager();
    }
}

VDK_API void RenderManager::close()
{
    vdk_debug::log("cerrando Render Manager..");
    if(instance != nullptr)
    {
        delete instance;
        instance = nullptr;
    }
    vdk_debug::log("Render Manager cerrado ..");
}

RenderManager::RenderManager()
{
    initRender();

}

RenderManager::~RenderManager()
{
    Ogre::MaterialManager::getSingleton().removeListener(_listener);
    delete _listener;
    _listener = nullptr;
    if(Ogre::RTShader::ShaderGenerator::getSingletonPtr())
    {
        Ogre::RTShader::ShaderGenerator::destroy();
    }
    Ogre::ResourceGroupManager::getSingleton().clearResourceGroup("General");
    _sceneManager->clearScene();
    _root->destroySceneManager(_sceneManager);
    if(_mainWindow)
        delete _mainWindow;
    
    //_root->shutdown();
    delete _root;
    _root = nullptr;
}

void RenderManager::initRender()
{
    Ogre::NameValuePairList params;

    vdk_debug::log("RUTA: " + std::filesystem::current_path().string());
    // root = Ogre::Root::getSingletonPtr();

    _root = new Ogre::Root("../dependencies/ogre/plugins.cfg");

    // Muestra la ruta actual en consola
    vdk_debug::log("RUTA: " + std::filesystem::current_path().string());

        // Crea el OverlaySystem para la UI
    _overlaySystem = new Ogre::OverlaySystem();
    //_overlaySystem = Ogre::OverlaySystem::getSingletonPtr();

    // OPENGL3
    _renderSystem = _root->getRenderSystemByName("OpenGL 3+ Rendering Subsystem");

    // Si no se encuentra openGL3, intentamos con D3D11
    if(!_renderSystem)
    {

        // intentamos con DIRECT3D11
        _renderSystem = _root->getRenderSystemByName("Direct3D11 Rendering Subsystem");

        if(!_renderSystem)
        {
            // TODO lanzar excepcion
            vdk_debug::error("Error: Render System no encontrado");
        }
    }

    _root->setRenderSystem(_renderSystem);
    _root->initialise(false);

    _mainWindow = new Window("Game", 300, 300, 1080, 720);
    params["FSAA"] = "4";     // Anti-aliasing
    params["vsync"] = "true"; // Sincronizacion vertical

    if(_mainWindow->_windowHandler)
    {
        params["externalWindowHandle"] = std::to_string((size_t)_mainWindow->_windowHandler);
    }

    WindowInfo &info = _mainWindow->_winInfo;

    _mainOgreWindow = _root->createRenderWindow(info.title, info.width, info.height, false, &params);
    if(!_mainOgreWindow)
    {
        vdk_debug::error("Error: No se pudo crear la ventana");
    }
    _mainWindow->_ogreWindow = _mainOgreWindow;

    _sceneManager = _root->createSceneManager();

    _sceneManager->addRenderQueueListener(_overlaySystem);

    // shaders
    Ogre::RTShader::ShaderGenerator::initialize();
    Ogre::RTShader::ShaderGenerator *shadergen = Ogre::RTShader::ShaderGenerator::getSingletonPtr();

    // Si no hay carpeta para los shaders, se crea (el m�todo hace el check solo)
    std::filesystem::create_directories("../tmp/ShaderCache");
    shadergen->setShaderCachePath("../tmp/ShaderCache");
    shadergen->addSceneManager(_sceneManager);

    // Listener para los shaders. Se encarga de resolver los shaders al no especificarlos
    _listener = new SGTechniqueResolverListener(shadergen);
    Ogre::MaterialManager::getSingleton().addListener(_listener);

    initResourceGroups();
}

VDK_API void RenderManager::renderFrame()
{
    _root->renderOneFrame(); // Renderiza un frame
}

VDK_API bool RenderManager::toggleLockMouse()
{
    lockedMouse = !lockedMouse;

    SDL_ShowCursor(lockedMouse ? SDL_DISABLE : SDL_ENABLE);
    SDL_SetRelativeMouseMode(lockedMouse ? SDL_TRUE : SDL_FALSE);

    return lockedMouse;
}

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
    Ogre::ResourceGroupManager::getSingleton().initialiseAllResourceGroups();
}

VDK_API void RenderManager::setUpMockScene()
{
    /*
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
    _camNode->setPosition(0, 0, 50);
    _camNode->lookAt(Ogre::Vector3(0, 0, -1), Ogre::Node::TS_PARENT);

    // creamos la camara en si
    Ogre::Camera *cam = _sceneManager->createCamera("myCam");
    cam->setNearClipDistance(5);
    cam->setAutoAspectRatio(true);
    cam->setFOVy(Ogre::Radian(Ogre::Degree(90)));
    _camNode->attachObject(cam);

    // notificamos a la ventana para que renderize la camara
    _mainOgreWindow->addViewport(cam);
    */

    // IMPORTANTE estos punteros no los controlamos xq en el delete de rendermanager se hace
    // clear scene PERO en situaciones normales tenemos q controlarlos.

    // finally, a silly simbad, altamente movible a un script completamente diferente
    // RenderObject *ogro = new RenderObject("Sinbad.mesh");
    // ogro->setPos(0, 0, 0);
    // ogro->setScale(2, 2, 2);
    // ogro->PlayAnimation("Dance", true);

    //// Test:crear una athene
    // RenderObject *athene = new RenderObject("athene.mesh");
    // athene->setPos(0, 0, -90);

    //// Test: Crear un pez
    // RenderObject *fish = new RenderObject("fish.mesh");
    // fish->setScale(3, 3, 3);
    // fish->setPos(-60, 0, -30);
    // fish->PlayAnimation("swim", true);

    //// crear a la miku
    // RenderObject *miku = new RenderObject("obj5mesh.002.mesh");
    // miku->setPos(60, 0, -30);
    // miku->pitch(90);
    // miku->PlayAnimation("my_animation", true);

    //// crear al minion
    // RenderObject *minion = new RenderObject("Minion.mesh");
    // minion->setPos(-40, -20, -10);
    // minion->setScale(2, 2, 2);
    // minion->PlayAnimation("my_animation", true);

    // std::vector<vdk_render::Keyframe> keyframes;
    // keyframes.push_back({0, new Ogre::Vector3(-40, -20, -10),
    //                         new Ogre::Vector3(2, 2, 2),
    //                         new Ogre::Quaternion(minion->getNode()->getOrientation())});
    // keyframes.push_back({1, new Ogre::Vector3(40, -20, -10),
    //                         new Ogre::Vector3(2, 2, 2),
    //                         new Ogre::Quaternion(minion->getNode()->getOrientation())});
    // keyframes.push_back({2, new Ogre::Vector3(-40, -20, -10),
    //                         new Ogre::Vector3(2, 2, 2),
    //                         new Ogre::Quaternion(minion->getNode()->getOrientation())});
    // minion->AddKeyframeAnimation("CustomAnimation", 2, keyframes);
    // minion->PlayAnimation("CustomAnimation", true);

    // RenderObject *shrek = new RenderObject("Ecelon_Ecelon_Shrek.mesh");
    // shrek->setPos(-40, -20, -70);
    // shrek->setScale(0.5, 0.5, 0.5);
    // shrek->PlayAnimation("my_animation", true);
}

// VDK_API void RenderManager::updateRenderObjects(float deltaTime)
//{
//     /*int i = 0;
//     for(RenderObject *renderObject : _renderObjects)
//     {
//         renderObject->Update(deltaTime);
//     }*/
// }

// VDK_API void RenderManager::subscribeRenderObject(RenderObject *renderObject)
//{
//     auto it = std::find(_renderObjects.begin(), _renderObjects.end(), renderObject);
//     if(renderObject && it == _renderObjects.end())
//         _renderObjects.push_back(renderObject);
// }

// VDK_API void RenderManager::desubscribeRenderObject(RenderObject *renderObject)
//{
//     auto it = std::remove(_renderObjects.begin(), _renderObjects.end(), renderObject);
//     if(it != _renderObjects.end())
//         _renderObjects.erase(it, _renderObjects.end());
// }

VDK_API void RenderManager::createMainCamera()
{
    //_mainCamera = ;
}
} // namespace vdk_render