#pragma once
#ifndef SCENE_CREATOR_H
#define SCENE_CREATOR_H

#include <vector>
#include <unordered_map>
#include <variant> //Cambiar esto por serializedObject
#include <string>

#include "../VDK_EC/SerializedObject.h"

namespace vdk_scene_loader {

	struct ComponentData {

		std::string className;
		bool isEnable;
		int id;

		//Aqui se escribiran las variables que se deban pasar al init del componente para su correcta creacion
		std::unordered_map<std::string, vdk_EC::SerializedObject> initVariables;  //Cambiar esto por serializedObject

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

}

#endif
