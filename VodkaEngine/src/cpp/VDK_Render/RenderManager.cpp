#include "RenderManager.h"

#include <filesystem>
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
#include <OgreShaderGenerator.h>
#include <OgreOverlaySystem.h> 
#include <OgreColourValue.h>

#include "Window.h"
#include <SDL.h>
#include <SDL_syswm.h>
#include "DebugMain.h"
#include "VDK_Utils/VdkException.h"
#include "OgrePlugin.h"
#include "OgreGpuProgramManager.h"
#include "OgreLogManager.h"
#include "VDK_Utils/checkML.h"
namespace vdk_render
{

VDK_API RenderManager* RenderManager::instance = nullptr;

VDK_API RenderManager* RenderManager::getInstance()
{
	return instance;
}

VDK_API void RenderManager::init()
{
	if (instance == nullptr)
	{
		try {

			vdk_debug::log(vdk_debug::getLoc(), "Inicializando Modulo de Render...");
			instance = new RenderManager();
			vdk_debug::log(vdk_debug::getLoc(), "Modulo de Render inicializado");
		}
		catch (vdk_Utils::VdkException e) {
			throw;
		}
	}
}

VDK_API void RenderManager::close()
{
	if (instance != nullptr)
	{
		instance->deleteOgreOverlay();
		vdk_debug::log(vdk_debug::getLoc(), "cerrando Render Manager...");
		delete instance;
		instance = nullptr;
		vdk_debug::log(vdk_debug::getLoc(), "Render Manager cerrado");
	}
}

RenderManager::RenderManager()
{
	try
	{
		initRender();
	}
	catch (vdk_Utils::VdkException e)
	{
		freeRender();
		throw;
	}

}

RenderManager::~RenderManager()
{
	freeRender();
}

void RenderManager::initRender()
{
	try
	{
		new Ogre::LogManager();
		Ogre::LogManager::getSingleton().createLog("ogre_log.txt", true, false, false);
		Ogre::NameValuePairList params;

		_root = new Ogre::Root("assets/plugins.cfg");

		// Crea el OverlaySystem para la UI
		_overlaySystem = new Ogre::OverlaySystem();
		//_overlaySystem = Ogre::OverlaySystem::getSingletonPtr();

		// OPENGL3
		_renderSystem = _root->getRenderSystemByName("OpenGL 3+ Rendering Subsystem");

		// Si no se encuentra openGL3, intentamos con D3D11
		if (!_renderSystem)
		{

			// intentamos con DIRECT3D11
			_renderSystem = _root->getRenderSystemByName("Direct3D11 Rendering Subsystem");

			if (!_renderSystem)
			{
				if (_overlaySystem != nullptr)
				{
					delete _overlaySystem;
					_overlaySystem = nullptr;
				}
				throw vdk_Utils::VdkException("Error: Ningun Render System encontrado. Revisa la ubicacion de la libreria de renderizado");
			}
		}

		_root->setRenderSystem(_renderSystem);
		_root->initialise(false);

		_mainWindow = new Window("Game", 300, 300, 1280, 720);
		params["FSAA"] = "4";     // Anti-aliasing
		params["vsync"] = "true"; // Sincronizacion vertical
		//params["border"] = "fixed";

		if (_mainWindow->_windowHandler)
		{
			params["externalWindowHandle"] = std::to_string((size_t)_mainWindow->_windowHandler);
		}

		WindowInfo& info = _mainWindow->_winInfo;

		_mainOgreWindow = _root->createRenderWindow(info.title, info.width, info.height, false, &params);
		if (!_mainOgreWindow)
		{
			if (_overlaySystem != nullptr)
			{
				delete _overlaySystem;
				_overlaySystem = nullptr;
			}

			throw vdk_Utils::VdkException("No se pudo crear la ventana");
		}
		_mainWindow->_ogreWindow = _mainOgreWindow;

		_sceneManager = _root->createSceneManager();

		_sceneManager->addRenderQueueListener(_overlaySystem);

		// shaders
		Ogre::RTShader::ShaderGenerator::initialize();
		Ogre::RTShader::ShaderGenerator* shadergen = Ogre::RTShader::ShaderGenerator::getSingletonPtr();

		// Si no hay carpeta para los shaders, se crea (el m�todo hace el check solo)
		std::filesystem::create_directories("./tmp/ShaderCache");
		shadergen->setShaderCachePath("./tmp/ShaderCache");
		shadergen->addSceneManager(_sceneManager);

		// Listener para los shaders. Se encarga de resolver los shaders al no especificarlos
		_listener = new SGTechniqueResolverListener(shadergen);
		Ogre::MaterialManager::getSingleton().addListener(_listener);


		initResourceGroups();

	}
	catch (const Ogre::Exception& e)
	{
		if (_overlaySystem != nullptr)
		{
			if (_sceneManager != nullptr)
			{
				_sceneManager->removeRenderQueueListener(_overlaySystem);
			}
			delete _overlaySystem;
			_overlaySystem = nullptr;
		}
		
		throw vdk_Utils::VdkException((e.getDescription() + " Revisa Instalacion").c_str());
	}
}

void RenderManager::freeRender()
{
	//Ogre::ResourceGroupManager::getSingleton().clearResourceGroup("General");
	auto groups = Ogre::ResourceGroupManager::getSingleton().getResourceGroups();
	for (const auto& group : groups)
	{
		Ogre::ResourceGroupManager::getSingleton().clearResourceGroup(group);
		Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup(group);
	}

	if (_listener) {

		Ogre::MaterialManager::getSingleton().removeListener(_listener);
		delete _listener;
		_listener = nullptr;
	}

	Ogre::MaterialManager::getSingleton().removeAll();
	Ogre::GpuProgramManager::getSingleton().removeAll();
	Ogre::HighLevelGpuProgramManager::getSingleton().removeAll();

	if (Ogre::RTShader::ShaderGenerator::getSingletonPtr())
	{
		Ogre::RTShader::ShaderGenerator::getSingletonPtr()->destroy();
	}

	if (_sceneManager) {
		_sceneManager->clearScene();
		_root->destroySceneManager(_sceneManager);
	}

	if (_mainWindow)
	{
		delete _mainWindow;
	}


	auto& pluginList = _root->getInstalledPlugins();
	for (auto* plugin : pluginList)
	{
		_root->unloadPlugin(plugin->getName());
	}

	if (_root) {
		_root->shutdown();
		delete _root;
		_root = nullptr;
	}
	//Ogre::LogManager::getSingleton().destroyLog("ogre_log.txt");
	delete Ogre::LogManager::getSingletonPtr();
}


VDK_API void RenderManager::renderFrame()
{
	try {

		_root->renderOneFrame(); // Renderiza un frame
	}
	catch (Ogre::Exception& e)
	{
		throw vdk_Utils::VdkException(("Error al renderizar: " + std::string(e.getDescription()) + " Revisa Instalacion").c_str());
	}
}

VDK_API void RenderManager::initResourceGroups()
{

	Ogre::ConfigFile cf;
	cf.load("Assets/resources.cfg");

	Ogre::String section, type, route;
	for (const auto& secIt : cf.getSettingsBySection())
	{
		section = secIt.first;

		for (auto& setting : secIt.second)
		{
			type = setting.first;   // FileSystem o Zip
			route = setting.second; // Ruta de la carpeta o archivo .zip
			if (std::filesystem::exists(route))
				Ogre::ResourceGroupManager::getSingleton().addResourceLocation(route, type, section);
			else
				vdk_debug::warning(vdk_debug::getLoc(), "La ruta {} no ha sido econtrada. Revisa el resources.cfg", route);
		}
	}
	Ogre::ResourceGroupManager::getSingleton().initialiseAllResourceGroups();
}

VDK_API void RenderManager::deleteOgreOverlay()
{
	_sceneManager->removeRenderQueueListener(_overlaySystem);
	delete _overlaySystem;
	_overlaySystem = nullptr;
}

VDK_API void RenderManager::setAmbientLight(vdk_Utils::Vektor3 v) {
	_sceneManager->setAmbientLight(Ogre::ColourValue(v.getX(), v.getY(), v.getZ()));
}
VDK_API void RenderManager::setSkyPlane(const std::string& text)
{
	Ogre::MaterialPtr mat = Ogre::MaterialManager::getSingleton().getByName(text);

	if(mat != nullptr)
	{
		Ogre::Plane plane;
		plane.d = 5000;
		plane.normal = Ogre::Vector3::NEGATIVE_UNIT_Y;

		_sceneManager->setSkyPlane(true, plane, text, 1500, 50, true, 1.5, 50, 50);
	}
	else
	{
		throw vdk_Utils::VdkException("No se ha encontrado el material del Skyplane");
	}
}
} // namespace vdk_render
