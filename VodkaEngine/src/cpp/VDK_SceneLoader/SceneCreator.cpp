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
		

		vdk_EC::GameObject* aux = _currentScene->addGameObject();

		_currentScene->setGameObjectId(aux, _deserializedData.entities[i].id);

		_currentScene->setActive(aux, _deserializedData.entities[i].isActive);

		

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