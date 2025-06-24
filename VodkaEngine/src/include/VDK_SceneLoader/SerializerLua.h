#pragma once
#ifndef SERIALIZER_LUA_H
#define SERIALIZER_LUA_H

#include <map>

#include "lua.hpp"
#include "LuaBridge.h"

#include "SceneCreator.h"


namespace vdk_scene_loader {
	
	/**
	 * @brief Deserializa una escena guardada en formato lua a un conjunto de datos interpretables por el creador de la escena
	 * 
	 * La clase implementa varios metodos para ir sacando la informacion mediante el formato planteado en el SceneCreator, el cual es mediante structs especificos con
	 * la informacion necesaria para crear componentes, entidades y escenas desde cero
	*/

	class SerializerLua {


	public:

		SerializerLua();

		~SerializerLua();

		/**
		 * @brief deserializa una escena definida en un fichero .lua, ademas ejecuta los scripts que indique la escena
		 * 
		 * @return devuelve el struct especifico SceneData definido en el SceneCreator que contiene la informacion necesaria para crear una sola escena.
		 * 
		 * Si el .lua, tiene una tabla con nombre _scriptsTableName, se intentaran ejecutar todas las entradas de esta tabla, suponiendo que rutas a 
		 * ficheros .lua desde el directorio de trabajo. Si la tabla no existe o el formato es incorrecto, no se ejecutara ningun script de lua
		*/
		SceneData* loadScene(const char* sceneRoute);

	private:
		
		/**
		 * @brief deserializa una entidad especificada
		 * @param  tabla de lua que contiene la informacion de la entidad que queremos deserializar
		 * @return devuelve un struct especifico EntityData definido en el SceneCreator que contiene la informacion necesaria para crear una sola entidad
		*/
		GameObjectData loadEntity(luabridge::LuaRef);


		/**
		 * @brief deserializa un componente especificado
		 * @param  tabla de lua que contiene la informacion del componente que queremos deserializar.
		 * @return devuelve un struct especifico ComponentData definido en el SceneCreator que contiene la informaci�n necesaria para crear un solo componente.
		*/
		ComponentData loadComponent(luabridge::LuaRef);

		/**
		 * @brief castea una variable al tipo especificado en el fichero.
		 * @param var tabla donde se encuentra la informacion de la variable.
		 * @return devuelve una instancia de la clase SrializaObject con la informacion pertinente de la variable casteada.
		*/
		vdk_EC::SerializedObject castTypes(luabridge::LuaRef var);

		/**
		 * @brief castea una variable al tipo especificado en el fichero de manera recursiva.
		 * @param var tabla donde se encuentra la informacion de la variable.
		 * @param typeIndex index del tipo que debe ser casteado para esa iteracion especifica.
		 * @param values tabla que almacena los valores que deben ser deserializados en esa iteracion.
		 * @return devuelve una instancia de la clase SrializaObject con la informacion pertinente de la variable casteada.
		*/
		vdk_EC::SerializedObject castTypes(luabridge::LuaRef var, int typeIndex, luabridge::LuaRef values);

		/**
		 * @brief te devuelve si una variable es basica o no
		 * @param type nombre del tipo de la variable a comprobar
		 * @return devuelve un booleano que indica si el tipo de la variable es basico o no
		*/
		bool isBasic(std::string type);

		/**
		 * @brief ejecuta los scripts indicados en el fichero de escena en una lista de scripts
		 * @param L estado de Lua
		 */
		void executeScripts(lua_State* L);


		const static char* _scriptsTableName;

		std::map<int, bool> _componentIds;
		std::map<int, bool> _entityIds;

	};


}


#endif