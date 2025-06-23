#include "SceneManager.h"
#include "EngineCore.h"

namespace vdk_core {

SceneManager* SceneManager::_instance = nullptr;

//inicializacion de la instancia del engine core, lo inicializamos en nullptr
EngineCore* SceneManager::_engineCore = nullptr;




void SceneManager::setEngineCore(EngineCore* engineCore)
{
	_engineCore = engineCore;
}



#pragma region metodos carga y descarga de escenas


VDK_API SceneManager* SceneManager::getInstance()
{
	return _instance;
}

VDK_API void SceneManager::init()
{
	if (_instance == nullptr)
	{
		_instance = new SceneManager();
	}
}

VDK_API void SceneManager::close()
{
	if (_instance != nullptr)
	{
		delete _instance;
	}
}

void SceneManager::loadScene(const std::string& sceneName)
{
	_engineCore->loadScene(sceneName);
}

void SceneManager::activeScene(const std::string& sceneName)
{
	_engineCore->activeScene(sceneName);
}

void SceneManager::unloadScene(const std::string& sceneName)
{
	_engineCore->unloadScene(sceneName);
}
void SceneManager::desactiveScene(const std::string& sceneName)
{
	_engineCore->desactiveScene(sceneName);
}

void SceneManager::restartScene(const std::string& sceneName)
{
	_engineCore->restartScene(sceneName);

}

#pragma endregion


#pragma region Metodos de cambio de objetos entre escenas


void SceneManager::changeGameObjectScene(vdk_EC::GameObject* gameObject, const std::optional<std::string>& newSceneName)
{
	_engineCore->changeGameObjectScene(gameObject, newSceneName);
}

void SceneManager::setPersistent(vdk_EC::GameObject* gameObject)
{
	_engineCore->setPersistent(gameObject);
}

#pragma endregion


}
