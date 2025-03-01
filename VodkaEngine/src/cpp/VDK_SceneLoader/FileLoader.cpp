
#include <variant>
#include <map>

#include "FileLoader.h"
#include "lua.hpp"
#include "LuaBridge.h"

#include "SceneCreator.h"


//using MyVariant = std::variant<int, float, std::string, char, bool, std::map<std::string,>>;


vdk_scene_loader::FileLoader::FileLoader(){



}

vdk_scene_loader::FileLoader::~FileLoader()
{


}

vdk_scene_loader::SceneData vdk_scene_loader::FileLoader::LoadScene(const char* route){

	lua_State* L = luaL_newstate(); //Si hay falta de memoria se devuelve null, hay otra opcion que es lua_newstate() 
									//que permite definir como se asigna y gestiona la memoria (allocator)

	SceneData data;

	if (!L) {

		std::cout << "No hay suficiente memoria para el estado de lua \n";

	}
	else {

		luaL_openlibs(L); //se cargan las librerias estandar de lua, esto podria ser omitible para lo que vamos a usar la clase

		if (luaL_dofile(L, route) != LUA_OK) {

			std::cout << "No se ha encontrado el archivo: " << route << " \n";

		}
		else {

			luabridge::LuaRef tableScene = luabridge::getGlobal(L, "Scene");

			if (!tableScene.isTable()) {

				std::cout << "Formato incorrecto en tabla de escena en archivo lua";

			}
			else {

				luabridge::LuaRef tableEntities = tableScene["Entidades"];

				if (!tableEntities.isTable()) {

					std::cout << "Formato incorrecto en tabla de entidades en archivo lua";

				}
				else {

					//std::map<std::string, std::variant<int, float, std::map<std::string, void*>>>; //Opcion B parseo correcto

					std::vector<vdk_scene_loader::EntityData> entities;

					//Se reserva la memoria del vector al tamaño de elementos en la propia tabla de lua, evitando asi usar punteros
					entities.reserve(tableEntities.length());

					for (int i = 0; i < tableEntities.length(); ++i) {

						entities[i] = LoadEntity(tableEntities[i]);

					}

					data.entities = entities;

				}

			}

		}

	}

	lua_close(L);

	return data;
	
}

vdk_scene_loader::EntityData vdk_scene_loader::FileLoader::LoadEntity(luabridge::LuaRef tableEntity){


	EntityData data;

	if (!tableEntity.isTable()) {

		std::cout << "La entidad no es una tabla en el archivo lua";

	}
	else {

		//En todas estas es necesario hacer una comprobacion del resultado de tableEntity ya que este no lanza excepcion sino que devuelve un TypeResult vacio o lleno
		//Dependiendo de si el casteo a sido correcto o no

		auto name = tableEntity["name"].cast<std::string>();

		if (name) {
			data.name = *name;
		}
		else {
			std::cout << "el nombre de la entidad no pudo castearse a string";
		}

		auto isActive = tableEntity["isActive"].cast<bool>();

		if (isActive) {
			data.isActive = *isActive;
		}
		else {
			std::cout << "el valor isActive de la entidad no pudo castearse a bool";
		}

		auto id = tableEntity["id"].cast<int>();

		if (id) {
			data.id = *id;
		}
		else {

			std::cout << "el id de la entidad no pudo castearse a int";

		}

		luabridge::LuaRef tableComponents = tableEntity["Componentes"];

		if (!tableComponents.isTable()) {

			std::cout << "Formato incorrecto en tabla de componentes en archivo lua";

		}
		else {

			//std::map<std::string, std::variant<int, float, std::map<std::string, void*>>>; //Opcion B parseo correcto

			std::vector<vdk_scene_loader::ComponentData> components;

			//Se reserva la memoria del vector al tamaño de elementos en la propia tabla de lua, evitando asi usar punteros
			components.reserve(tableComponents.length());

			for (int i = 0; i < tableComponents.length(); ++i) {

				components[i] = LoadComponent(tableComponents[i]);
			}

			data.components = components;

		}


	}

	return data;

}

vdk_scene_loader::ComponentData vdk_scene_loader::FileLoader::LoadComponent(luabridge::LuaRef tableComponent) {


	ComponentData data;

	if (!tableComponent.isTable()) {

		std::cout << "El componente no es una tabla en el archivo lua";

	}
	else {

		auto className = tableComponent["className"].cast<std::string>();

		if (className) {
			data.className = *className;
		}
		else {
			std::cout << "el nombre de la clase de la entidad no pudo castearse a string";
		}

		auto isEnable = tableComponent["isEnable"].cast<bool>();

		if (isEnable) {
			data.isEnable = *isEnable;
		}
		else {

			std::cout << "el valor isEnable de la entidad no pudo castearse a bool";

		}

		auto id = tableComponent["id"].cast<int>();

		if (id) {
			data.id = *id;
		}
		else {

			std::cout << "el id de la entidad no pudo castearse a int";

		}

		luabridge::LuaRef variablesConstructor = tableComponent["variablesConstructor"];

		std::unordered_map<std::string, std::variant<int, float, double, char, std::string, bool>> initVariables;

		for (int i = 0; i < variablesConstructor.length(); ++i) {

			luabridge::LuaRef var = variablesConstructor[i];

			if (var["type"] == "int") {

				auto value = var["value"].cast<int>();

				if (value) {
					
					initVariables[var["name"]] = *value;

				}
				else {
					std::cout << "no se puedo castear el int del valor inicial: " << var["name"];
				}

			}
			else if (var["type"] == "float") {

				auto value = var["value"].cast<float>();

				if (value) {

					initVariables[var["name"]] = *value;

				}
				else {
					std::cout << "no se puedo castear el float del valor inicial: " << var["name"];
				}

			}
			else if (var["type"] == "double") {

				auto value = var["value"].cast<double>();

				if (value) {

					initVariables[var["name"]] = *value;

				}
				else {
					std::cout << "no se puedo castear el double del valor inicial: " << var["name"];
				}

			}
			else if (var["type"] == "long") {

				auto value = var["value"].cast<long>();

				if (value) {

					initVariables[var["name"]] = *value;

				}
				else {
					std::cout << "no se puedo castear el long del valor inicial: " << var["name"];
				}

			}
			else if (var["type"] == "short") {

				auto value = var["value"].cast<short>();

				if (value) {

					initVariables[var["name"]] = *value;

				}
				else {
					std::cout << "no se puedo castear el short del valor inicial: " << var["name"];
				}

			}
			else if (var["type"] == "bool") {

				auto value = var["value"].cast<bool>();

				if (value) {

					initVariables[var["name"]] = *value;

				}
				else {
					std::cout << "no se puedo castear el bool del valor inicial: " << var["name"];
				}

			}
			else if (var["type"] == "char") {

				auto value = var["value"].cast<char>();

				if (value) {

					initVariables[var["name"]] = *value;

				}
				else {
					std::cout << "no se puedo castear el char del valor inicial: " << var["name"];
				}

			}
			else if (var["type"] == "string") {

				auto value = var["value"].cast<std::string>();

				if (value) {

					initVariables[var["name"]] = *value;

				}
				else {
					std::cout << "no se puedo castear el string del valor inicial: " << var["name"];
				}

			}


		}

		data.initVariables = initVariables;

	}

	return data;


}
