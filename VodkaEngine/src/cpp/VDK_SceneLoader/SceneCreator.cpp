#include "SceneCreator.h"
#include "SerializerLua.h"
#include "VDK_EC/Scene.h"
#include "VDK_EC/GameObject.h"
#include "VDK_EC/Component.h"
#include "VDK_EC/ComponentFactory.h"

vdk_scene_loader::SceneCreator::SceneCreator(const char* sceneRoute, const char* prefabsRoute) : 
	_routeScene(sceneRoute), _routePrefabsInfo(prefabsRoute) {

	//a futuro si se crean mas deserializadores se hara una distincion para la obtencion de la informacion

}

vdk_EC::Scene* vdk_scene_loader::SceneCreator::DeserializeCreateAndInitialitate() {

	vdk_EC::Scene* scene = new vdk_EC::Scene();

	SerializerLua deserializer;

	_deserializedData = deserializer.loadScene(_routeScene, _routePrefabsInfo);

	objectsAndComponentsCreation();

	componetsInitialitation();

	return scene;

}

void vdk_scene_loader::SceneCreator::AwakeStartAndEnable() {

	if (_deserializedData != nullptr) {

		componentsAwakening();

		componentsStarting();

		componentsEnabling();

	}
	else {

		std::cout << "informacion de la escena no esta deserializada aun";

	}
	
}

vdk_scene_loader::SceneCreator::~SceneCreator() {

	//Se asume que la escena se encarga de borrar cada uno de los componentes evitando los memory leaks.
	_infoObjectsMap.clear();
}

void vdk_scene_loader::SceneCreator::objectsAndComponentsCreation() {

	//Primero se recorre los datos deserializados

	for (GameObjectData GOD : _deserializedData->gameObjects)
	{
		//Se van a�adiendo los gameObjects vacios a la escena
		vdk_EC::GameObject* auxGO = _currentScene->addGameObject();

		_currentScene->setGameObjectId(auxGO, GOD.id);

		_currentScene->setActiveWithoutOnEnableOnDisable(auxGO, GOD.isActive);

		for (ComponentData CD : GOD.components) {

			vdk_EC::Component* auxComp = _currentScene->addComponent(CD.className, auxGO, false);

			_currentScene->setComponentId(auxComp, CD.id);

			_currentScene->setEnableWithoutOnEnableOnDisable(auxComp, CD.isEnable);

			//Formato que se sigue para guardar la informacion de los componentes en el unordered_map
			std::pair<vdk_EC::uid_t, std::pair<std::unordered_map<std::string, vdk_EC::SerializedObject>, vdk_EC::Component*>> ComponentData = {

				unsigned(CD.id),

				{
					CD.initVariables,
					auxComp
				}
			};

			_infoObjectsMap.insert(ComponentData);

		}

	}

	//TODO Creacion de los prefabs junto a sus componentes

	std::cout << "Creacion sin problemas" << std::endl;

}

void vdk_scene_loader::SceneCreator::componetsInitialitation() {

	for (auto info : _infoObjectsMap) {

		_currentScene->initComponent(info.second.first, info.second.second);

	}

	std::cout << "inicializacion sin problemas" << std::endl;

}

void vdk_scene_loader::SceneCreator::componentsAwakening() {

	for (auto it = _infoObjectsMap.begin(); it != _infoObjectsMap.end(); ++it) {

		(*it).second.second->awake();

	}

	std::cout << "awake sin problemas" << std::endl;

}

void vdk_scene_loader::SceneCreator::componentsStarting() {

	for (auto it = _infoObjectsMap.begin(); it != _infoObjectsMap.end(); ++it) {

		(*it).second.second->start();

	}

	std::cout << "start sin problemas" << std::endl;

}

void vdk_scene_loader::SceneCreator::componentsEnabling() {

	for (auto it = _infoObjectsMap.begin(); it != _infoObjectsMap.end(); ++it) {

		//llamar al onEnable solo de los componentes que esten activos
		if (_currentScene->isComponentEnabledInScene((*it).second.second)) {

			(*it).second.second->onEnable();
		}


	}

	std::cout << "enable sin problemas" << std::endl;
}