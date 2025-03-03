
#include <variant>
#include <map>
#include <unordered_map>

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

vdk_scene_loader::SceneData vdk_scene_loader::FileLoader::loadScene(const char* route){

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

						entities[i] = loadEntity(tableEntities[i]);

					}

					data.entities = entities;

				}

			}

		}

	}

	lua_close(L);

	return data;
	
}

vdk_scene_loader::EntityData vdk_scene_loader::FileLoader::loadEntity(luabridge::LuaRef tableEntity){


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

				components[i] = loadComponent(tableComponents[i]);
			}

			data.components = components;

		}


	}

	return data;

}

vdk_scene_loader::ComponentData vdk_scene_loader::FileLoader::loadComponent(luabridge::LuaRef tableComponent) {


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

		//SUSTITUIRLO por serializedObject
		std::unordered_map<std::string, vdk_EC::SerializedObject> initVariables;

		for (int i = 0; i < variablesConstructor.length(); ++i) {

			luabridge::LuaRef var = variablesConstructor[i];


			if (var["type"] == "vector") {

				

			}
			else {

				initVariables[var["name"]] = castTypes(var, 2);

			}
			


		}

		data.initVariables = initVariables;

	}

	return data;


}

vdk_EC::SerializedObject vdk_scene_loader::FileLoader::castTypes(luabridge::LuaRef var, int typeIndex)
{
	return castTypes(var, typeIndex, var["value"]);
}

vdk_EC::SerializedObject vdk_scene_loader::FileLoader::castTypes(luabridge::LuaRef var, int typeIndex, luabridge::LuaRef values) {

	if (var[typeIndex] == "int") {

		auto value = values.cast<int>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el int del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "unsigned int") {

		auto value = values.cast<unsigned int>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el unsigned int del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "float") {

		auto value = values.cast<float>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el float del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "double") {

		auto value = values.cast<double>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el double del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "long double") {

		auto value = values.cast<long double>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el long double del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "long") {

		auto value = values.cast<long>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el long del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "unsigned long") {

		auto value = values.cast<unsigned long>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el unsigned long del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "long long") {

		auto value = values.cast<long long>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el long long del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "unsigned long long") {

		auto value = values.cast<unsigned long long>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el unsigned long long del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "short") {

		auto value = values.cast<short>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el short del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "unsigned short") {

		auto value = values.cast<unsigned short>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el unsigned short del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "bool") {

		auto value = values.cast<bool>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el bool del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "char") {

		auto value = values.cast<char>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el char del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "signed char") {

		auto value = values.cast<signed char>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el signed char del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "unsigned char") {

		auto value = values.cast<unsigned char>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el unsigned char del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "wchar_t") {

		auto value = values.cast<wchar_t>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el wchar_t del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "char16_t") {

		auto value = values.cast<char16_t>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el char16_t del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "char32_t") {

		auto value = values.cast<char32_t>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el char32_t del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "string") {

		auto value = values.cast<std::string>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el string del valor inicial: " << var["name"];
		}

	}
	else if (var[typeIndex] == "vector") {

		luabridge::LuaRef vValues = values;

		std::unordered_map<std::string, vdk_EC::SerializedObject> sMap;

		if (!vValues.isTable()) {

			std::cout << "values of vector: " << var["name"] << " are not in a proper table";

		}
		else {

			for (int i = 0; i < vValues.length(); ++i) {

				sMap[std::to_string(i)] = castTypes(var, typeIndex + 1, vValues[i]);

			}

			vdk_EC::SerializedObject sObject(true, std::nullopt, sMap);

			return sObject;

		}

		

	}
	else {

		std::cout << "El tipo establecido en la variable " << var["name"] << " no puede ser casteado";

	}

}

bool vdk_scene_loader::FileLoader::isBasic(std::string type){

	bool basic = false;

	if(type == "int" || type == "unsigned int" || type == "float" || type == "double" || type == "long double" || type == "long"
		|| type == "unsigned long" || type == "long long" || type == "unsigned long long" || type == "short" || type == "unsigned short"
		|| type == "bool" || type == "char" || type == "signed char" || type == "unsigned char" || type == "wchar_t" || type == "char16_t"
		|| type == "char32_t" || type == "string") {

		basic = true;

	}

	return basic;

}


