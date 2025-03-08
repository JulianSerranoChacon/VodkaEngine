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

		/**
		 * @brief Creador del SceneCreator al cual se le debe pasar la ruta del archivo a cargar y la escena en la que se debe cargar dicha informacion. Cabe destacar que 
		 el creador esta abierto a cambios una vez se implementen nuevos formatos de guardado de escenas. 
		 * @param route ruta del archivo de la escena a cargar
		 * @param scene instancia de escena en la que se debe cargar la informacion
		*/
		SceneCreator(const char* route, vdk_EC::Scene* scene);

		/**
		 * @brief Destructor de la clase SceneCreator. Destruye el puntero a la escena actual cargada y limpia el map con la informacion de los componentes
		*/
		~SceneCreator();

	private:

		/**
		 * @brief Se encarga de crear los gameObjects junto con los componentes dada la informacion devuelta por el serializador. Ademas estos ultimos los almacena en la _infoObjectMap
		 * para mas tarde poder llamar correctamente al resto de metodos
		*/
		void ObjectsAndComponentsCreation();

		/**
		 * @brief Se encarga de inicializar los componentes mediante el paso de las variables de inicializacion necesarias
		*/
		void ObjectsAndComponetsInitialitation();

		/**
		 * @brief Llama al awake de todos los componentes creados
		*/
		void ObjectsAndComponentsAwakening();

		/**
		 * @brief Llama al start de todos los componentes creados
		*/
		void ObjectsAndComponentsStarting();

		/**
		 * @brief Llama al onEnable de todos los componentes creados
		*/
		void ObjectsAndComponentsEnabling();

		/**
		 * @brief unordered_map en el cual se almacena el id junto con la informacion de inicializacion y un puntero a cada componente, esto con el objetivo de facilitar el recorrido 
		 * de los componentes en el init, awake, start y onEnable
		*/
		std::unordered_map<vdk_EC::uid_t, std::pair<std::unordered_map<std::string, vdk_EC::SerializedObject>, vdk_EC::Component* >> _infoObjectsMap;

		/**
		 * @brief Informacion devuelta por el deserializador pertinente
		*/
		SceneData _deserializedData;

		/**
		 * @brief Puntero a la escena en la que se deserializa la informacion cargada del fichero
		*/
		vdk_EC::Scene* _currentScene;

	};

}

#endif
