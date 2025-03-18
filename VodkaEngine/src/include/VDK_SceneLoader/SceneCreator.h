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

	/**
	 * @brief Informacion minima y necesaria del componente para poder inicializarlo desde cero
	 * @param className Nombre concreto de la clase del componente siguiendo el formato de typeID, ejemplo (class vdk_EC::MyComponent)
	 * @param isEnable Dato que indica si el componente debe de estar activo al inicial la escena o no
	 * @param id Identificador unico asignado al componente concreto
	 * @param initVariables Map que almacena el nombre de las variables iniciales y el valor de estas
	*/
	struct ComponentData {

		std::string className;
		bool isEnable;
		int id;

		//Aqui se escribiran las variables que se deban pasar al init del componente para su correcta creacion
		std::unordered_map<std::string, vdk_EC::SerializedObject> initVariables;

	};

	/**
	 * @brief Informacion minima necesaria para poder inicializar un gameObject desde cero
	 * @param name Nombre especifico del gameObject
	 * @param isActive Dato que indica si el gameObject esta activo al inicio de la escena o no
	 * @param id Identificador unico asignado al gameObject concreto
	 * @param components Vector de componentes que pose el gameObject
	*/
	struct GameObjectData {

		std::string name;
		bool isActive;
		int id;

		std::vector<ComponentData> components;

	};

	/**
	 * @brief Informacion minima necesaria para poder inicializar una escena desde cero
	 * @param entities Vector de gameObjects
	*/
	struct SceneData {

		std::vector<GameObjectData> gameObjects;
		std::vector<GameObjectData> prefabs;

	};

	/**
	 * @brief Encargada de crear las instancias de las entidades con sus componentes para una escena especifica y a su vez de inicializarlas mas adelante. Para ello utilizara los datos
	 * obtenidos de los serializers que deben venir en el formato struct especificado arriba.
	*/
	VDK_API class SceneCreator {

	public:

		/**
		 * @brief Creador del SceneCreator al cual se le debe pasar la ruta del archivo a cargar y la escena en la que se debe cargar dicha informacion.
		 * @param route ruta del archivo de la escena a cargar
		 * @param scene instancia de escena en la que se debe cargar la informacion
		*/
		VDK_API SceneCreator(const char* sceneRoute, const char* prefabsRoute, vdk_EC::Scene* scene);

		/**
		 * @brief Destructor de la clase SceneCreator, limpia el map con la informacion de los componentes
		*/
		VDK_API ~SceneCreator();

		/**
		 * @brief Se encarga de crear he inicializar los gameObjects y sus componentes segun la informacion de la escena deserializada por el deserializador.
		*/
		VDK_API void DeserializeCreateAndInitialitate();

		/**
		 * @brief Se encarga de hacer la pasada de awake, start y enable de cada uno de los gameObjects junto a sus componentes. No funcionara su llamada hasta que antes se 
		 * llame a DeserializeCreateAndInitialitate
		*/
		VDK_API void AwakeStartAndEnable();

	private:

		/**
		 * @brief Se encarga de crear los gameObjects junto con los componentes dada la informacion devuelta por el serializador. Ademas estos ultimos los almacena en la _infoObjectMap
		 * para mas tarde poder llamar correctamente al resto de metodos
		*/
		void objectsAndComponentsCreation();

		/**
		 * @brief Se encarga de inicializar los componentes mediante el paso de las variables de inicializacion necesarias
		*/
		void componetsInitialitation();

		/**
		 * @brief Llama al awake de todos los componentes creados
		*/
		void componentsAwakening();

		/**
		 * @brief Llama al start de todos los componentes creados
		*/
		void componentsStarting();

		/**
		 * @brief Llama al onEnable de todos los componentes creados
		*/
		void componentsEnabling();

		/**
		 * @brief unordered_map en el cual se almacena el id junto con la informacion de inicializacion y un puntero a cada componente, esto con el objetivo de facilitar el recorrido 
		 * de los componentes en el init, awake, start y onEnable
		*/
		std::unordered_map<vdk_EC::uid_t, std::pair<std::unordered_map<std::string, vdk_EC::SerializedObject>, vdk_EC::Component* >> _infoObjectsMap;

		/**
		 * @brief Informacion devuelta por el deserializador pertinente
		*/
		SceneData* _deserializedData = nullptr;

		/**
		 * @brief Puntero a la escena en la que se deserializa la informacion cargada del fichero
		*/
		vdk_EC::Scene* _currentScene;
		
		/**
		 * @brief ruta al fichero de texto con la informacion de escena que se debe crear
		*/
		const char* _routeScene;

		const char* _routePrefabsInfo;

	};

}

#endif
