#include "SceneCreator.h"
#include "SerializerLua.h"
#include "VDK_EC/Scene.h"
#include "VDK_EC/GameObject.h"

vdk_scene_loader::SceneCreator::SceneCreator(const char* route, vdk_EC::Scene* scene) : _currentScene(scene) {

	//Ha futuro si se crean mas deserializadores se hara una distincion para la obtencion de la informacion

	SerializerLua deserializer;

	_deserializedData = deserializer.loadScene(route);

	ObjectsCreation();

}

vdk_scene_loader::SceneCreator::~SceneCreator() {



}

void vdk_scene_loader::SceneCreator::ObjectsCreation() {

	for (int i = 0; i < _deserializedData.entities.size(); ++i) {
		

		vdk_EC::GameObject* auxGO = _currentScene->addGameObject();

		_currentScene->setGameObjectId(auxGO, _deserializedData.entities[i].id);

		_currentScene->setActive(auxGO, _deserializedData.entities[i].isActive);

		for (int j = 0; j < _deserializedData.entities[i].components.size(); ++j) {

			vdk_EC::Component* auxComp = _currentScene->addComponent(_deserializedData.entities[i].components[i].className, auxGO, false);

			_currentScene->setComponentId(auxComp, _deserializedData.entities[i].components[i].id);

			_currentScene->setEnable(auxComp, _deserializedData.entities[i].components[i].isEnable);

			std::pair<vdk_EC::uid_t, std::pair<std::unordered_map<std::string, vdk_EC::SerializedObject>, vdk_EC::Component*>> ComponentData = {

				_deserializedData.entities[i].components[i].id,
				{
					_deserializedData.entities[i].components[i].initVariables,
					auxComp
				}
			};

			_infoObjectsMap.insert(ComponentData);

		}

	}

}

void vdk_scene_loader::SceneCreator::ObjectsAndComponetsInitialitation() {



}

void vdk_scene_loader::SceneCreator::ObjectsAndComponentsAwakening() {



}

void vdk_scene_loader::SceneCreator::ObjectsAndComponentsStarting() {



}

void vdk_scene_loader::SceneCreator::ObjectsAndComponentsEnabling() {



}