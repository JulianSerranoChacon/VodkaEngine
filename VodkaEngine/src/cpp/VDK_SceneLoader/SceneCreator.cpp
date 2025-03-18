#include "SceneCreator.h"
#include "SerializerLua.h"
#include "VDK_EC/Scene.h"
#include "VDK_EC/GameObject.h"
#include "VDK_EC/Component.h"
#include "VDK_EC/ComponentFactory.h"

vdk_scene_loader::SceneCreator::SceneCreator(const char* sceneRoute, const char* prefabsRoute, vdk_EC::Scene* scene) : 
	_routeScene(sceneRoute), _routePrefabsInfo(prefabsRoute), _currentScene(scene) {

	//a futuro si se crean mas deserializadores se hara una distincion para la obtencion de la informacion

}

void vdk_scene_loader::SceneCreator::DeserializeCreateAndInitialitate() {

	SerializerLua deserializer;

	_deserializedData = deserializer.loadScene(_routeScene, _routePrefabsInfo);

	objectsAndComponentsCreation();

	componetsInitialitation();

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
	for (int i = 0; i < _deserializedData->gameObjects.size(); ++i) {
		
		//Se van a�adiendo los gameObjects vacios a la escena
		vdk_EC::GameObject* auxGO = _currentScene->addGameObject();

		_currentScene->setGameObjectId(auxGO, _deserializedData->gameObjects[i].id);

		_currentScene->setActiveWithoutOnEnableOnDisable(auxGO, _deserializedData->gameObjects[i].isActive);

		//Se recorren los componentes de la entidad para ir creandolos sin inicializarlos
		for (int j = 0; j < _deserializedData->gameObjects[i].components.size(); ++j) {

			vdk_EC::Component* auxComp = _currentScene->addComponent(_deserializedData->gameObjects[i].components[j].className, auxGO, false);

			_currentScene->setComponentId(auxComp, _deserializedData->gameObjects[i].components[j].id);

			_currentScene->setEnableWithoutOnEnableOnDisable(auxComp, _deserializedData->gameObjects[i].components[j].isEnable);

			//Formato que se sigue para guardar la informacion de los componentes en el unordered_map
			std::pair<vdk_EC::uid_t, std::pair<std::unordered_map<std::string, vdk_EC::SerializedObject>, vdk_EC::Component*>> ComponentData = {

				unsigned(_deserializedData->gameObjects[i].components[j].id),

				{
					_deserializedData->gameObjects[i].components[j].initVariables,
					auxComp
				}
			};

			_infoObjectsMap.insert(ComponentData);

		}

	}

	std::cout << "Creacion sin problemas" << std::endl;

}

void vdk_scene_loader::SceneCreator::componetsInitialitation() {

	for (auto it = _infoObjectsMap.begin(); it != _infoObjectsMap.end(); ++it) {

		_currentScene->initComponent((*it).second.first, (*it).second.second);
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