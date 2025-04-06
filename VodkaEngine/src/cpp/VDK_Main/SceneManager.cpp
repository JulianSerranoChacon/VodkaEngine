#include "SceneManager.h"
#include "EngineCore.h"

namespace vdk_main {


//inicializacion de la instancia del engine core, lo inicializamos en nullptr
EngineCore* SceneManager::_engineCore = nullptr;


void vdk_main::SceneManager::setEngineCore(EngineCore* engineCore)
{
	_engineCore = engineCore;
}


//METODOS CARGA Y DESCARGA DE ESCENAS


void SceneManager::loadScene(std::string sceneName)
{
	_engineCore->loadScene(sceneName);
}

void SceneManager::activeScene(std::string sceneName, bool useLoaded)
{
	_engineCore->activeScene(sceneName);
}

void SceneManager::unloadScene(std::string sceneName)
{
	_engineCore->loadScene(sceneName);
}
void SceneManager::desactiveScene(std::string sceneName)
{
	_engineCore->loadScene(sceneName);
}




}
