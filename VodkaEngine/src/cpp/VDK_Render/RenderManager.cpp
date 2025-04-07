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


#include "Window.h"
//#include "RenderObject.h"
//#include "GameObject.h"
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
    if (instance == nullptr)
    {
        instance = new RenderManager();
    }
}

VDK_API void RenderManager::close()
{
    vdk_debug::log("cerrando Render Manager..");
    if (instance != nullptr)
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
    Ogre::MaterialManager::getSingleton().removeAll();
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

    _root = new Ogre::Root("Assets/plugins.cfg");

    // Muestra la ruta actual en consola
    vdk_debug::log("RUTA: " + std::filesystem::current_path().string());

    // OPENGL3
    _renderSystem = _root->getRenderSystemByName("OpenGL 3+ Rendering Subsystem");

    // Si no se encuentra openGL3, intentamos con D3D11
    if(!_renderSystem)
    {

        // intentamos con DIRECT3D11
        _renderSystem = _root->getRenderSystemByName("Direct3D11 Rendering Subsystem");

        if(!_renderSystem)
        {
            //TODO lanzar excepcion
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
    try {

    _root->renderOneFrame(); // Renderiza un frame
    }
	catch (Ogre::Exception& e)
	{
		std::cout << "Error al renderizar: " + std::string(e.getFullDescription()) << "\n";
	}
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
    cf.load("../build/Assets/resources.cfg");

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
} // namespace vdk_render
