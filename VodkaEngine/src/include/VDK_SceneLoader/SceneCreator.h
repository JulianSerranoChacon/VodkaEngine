#pragma once
#ifndef SCENE_CREATOR_H
#define SCENE_CREATOR_H

#include <vector>
#include <unordered_map>
#include <variant> //Cambiar esto por serializedObject
#include <string>

#include "VDK_EC/SerializedObject.h"

namespace vdk_EC {

	class Scene;
	class Component;

}

namespace vdk_scene_loader {

	struct ComponentData {

		std::string className;
		bool isEnable;
		int id;

		//Aqui se escribiran las variables que se deban pasar al init del componente para su correcta creacion
		std::unordered_map<std::string, vdk_EC::SerializedObject> initVariables;

	};

	struct EntityData {

		std::string name;
		bool isActive;
		int id;

		std::vector<ComponentData> components;

	};

	struct SceneData {

		std::vector<EntityData> entities;
	};

	/**
	 * @brief Encargada de crear las instancias de las entidades con sus componentes para una escena especifica y a su vez de inicializarlas mas adelante. Para ello utilizara los datos
	 * obtenidos de los serializers que deben venir en el formato struct especificado arriba.
	*/
	class SceneCreator {

	public:

		SceneCreator(const char* route, vdk_EC::Scene* scene);

		~SceneCreator();

	private:


		void ObjectsAndComponentsCreation();

		void ObjectsAndComponetsInitialitation();

		void ObjectsAndComponentsAwakening();

		void ObjectsAndComponentsStarting();

		void ObjectsAndComponentsEnabling();

		std::unordered_map<vdk_EC::uid_t, std::pair<std::unordered_map<std::string, vdk_EC::SerializedObject>, vdk_EC::Component* >> _infoObjectsMap;

		SceneData _deserializedData;

		vdk_EC::Scene* _currentScene;

	};

}

#endif
