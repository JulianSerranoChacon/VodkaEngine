#include "SceneCreator.h"
#include "SerializerLua.h"
#include "VDK_EC/Scene.h"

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