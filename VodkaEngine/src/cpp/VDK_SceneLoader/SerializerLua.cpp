
#include <variant>
#include <map>
#include <unordered_map>

#include "SerializerLua.h"
#include "lua.hpp"
#include "LuaBridge.h"

#include "SceneCreator.h"


#pragma region Constructors/Destructors

vdk_scene_loader::SerializerLua::SerializerLua(){



}

vdk_scene_loader::SerializerLua::~SerializerLua()
{


}

#pragma endregion

#pragma region Loads
vdk_scene_loader::SceneData* vdk_scene_loader::SerializerLua::loadScene(const char* sceneRoute, const char* prefabsRoute){

	//Se carga un estado de lua. se puede usar lua_newstate() para hacer una gestion propia de la memoria pero esto se ve innecesario para este caso
	//En caso de que falte memoria esto devolvera null
	lua_State* L = luaL_newstate(); 

	lua_State* prefabsL = luaL_newstate();

	SceneData* data = new SceneData; //MIRAR PARA EVITAR LOS MEMORY LEAKS

	if (!L || !prefabsL) {

		std::cout << "No hay suficiente memoria para el estado de lua \n";

	}
	else {

		//se cargan las librerias estandar de lua, esto podria ser omitible para lo que vamos a usar la clase
		luaL_openlibs(L); 

		//Se abre el fichero .lua en el estado L creado anteriormente
		if (luaL_dofile(L, sceneRoute) != LUA_OK) {

			std::cout << "No se ha encontrado el archivo: " << sceneRoute << " \n";

		}
		else {

			if (luaL_dofile(prefabsL, prefabsRoute) != LUA_OK) {

				//Se toma la tabla de scene
				luabridge::LuaRef tableScene = luabridge::getGlobal(L, "Scene");

				if (!tableScene.isTable()) {

					std::cout << "Formato incorrecto en tabla de escena en archivo lua";

				}
				else {

					//Tomamos de la tabla de escena la tabla de entidades
					luabridge::LuaRef tableGameObjects = tableScene["GameObjects"];

					luabridge::LuaRef tablePrefabs = tableScene["Prefabs"];

					if (!tableGameObjects.isTable()) {

						std::cout << "Formato incorrecto en tabla de GameObjects en archivo lua";

					}
					else {

						//Se crea un vector de GameObjects
						std::vector<vdk_scene_loader::GameObjectData> gameObjects;

						//Al tener keys en palabras hay que usar iterator en la tabla, no se puede poner el index
						for (luabridge::Iterator it(tableGameObjects); !it.isNil(); ++it) {

							gameObjects.push_back(loadEntity(it.value()));

						}

						data->gameObjects = gameObjects;

					}

					if (!tablePrefabs.isTable()) {

						std::cout << "Formato incorrecto en tabla de Prefabs en archivo lua";

					}
					else {

						//Se toma la tabla de scene
						luabridge::LuaRef tablePrefabsInfo = luabridge::getGlobal(prefabsL, "Prefabs");

						if (!tablePrefabs.isTable()) {

							std::cout << "Formato incorrecto en tabla de escena en archivo lua";

						}
						else {

							//Se crea un vector de GameObjects
							std::vector<vdk_scene_loader::GameObjectData> prefabs;

							//Al tener keys en palabras hay que usar iterator en la tabla, no se puede poner el index
							for (luabridge::Iterator it(tablePrefabs); !it.isNil(); ++it) {

								prefabs.push_back(loadPrefabs(it.value(), tablePrefabsInfo));

							}

							data->prefabs = prefabs;

						}

					}

				}

			}
			else {

				std::cout << "No se ha encontrado el archivo: " << prefabsRoute << " \n";

			}
			

		}

	}

	lua_close(L);

	return data;
	
}

vdk_scene_loader::GameObjectData vdk_scene_loader::SerializerLua::loadEntity(luabridge::LuaRef tableEntity){


	GameObjectData data;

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

		//se crea la tabla de componentes
		luabridge::LuaRef tableComponents = tableEntity["Components"];

		if (!tableComponents.isTable()) {

			std::cout << "Formato incorrecto en tabla de componentes en archivo lua";

		}
		else {

			std::vector<vdk_scene_loader::ComponentData> components;

			for (luabridge::Iterator it(tableComponents); !it.isNil(); ++it) {

				components.push_back(loadComponent(it.value()));
			}

			data.components = components;

		}


	}

	return data;

}

vdk_scene_loader::GameObjectData vdk_scene_loader::SerializerLua::loadPrefabs(luabridge::LuaRef tablePrefabs, luabridge::LuaRef prefabsInformation)
{
	
	GameObjectData data;

	if (!tablePrefabs.isTable()) {

		std::cout << "La entidad no es una tabla en el archivo lua";

	}
	else {

		//En todas estas es necesario hacer una comprobacion del resultado de tableEntity ya que este no lanza excepcion sino que devuelve un TypeResult vacio o lleno
		//Dependiendo de si el casteo a sido correcto o no
		auto name = tablePrefabs["name"].cast<std::string>();

		if (name) {
			data.name = *name;
		}
		else {
			std::cout << "el nombre de la entidad no pudo castearse a string";
		}

		auto id = tablePrefabs["id"].cast<int>();

		if (id) {
			data.id = *id;
		}
		else {

			std::cout << "el id de la entidad no pudo castearse a int";

		}

		//se crea la tabla de componentes
		luabridge::LuaRef tableComponents = prefabsInformation[name]["Components"];

		if (!tableComponents.isTable()) {

			std::cout << "Formato incorrecto en tabla de componentes en archivo lua";

		}
		else {

			std::vector<vdk_scene_loader::ComponentData> components;

			for (luabridge::Iterator it(tableComponents); !it.isNil(); ++it) {

				components.push_back(loadComponent(it.value()));
			}

			data.components = components;

		}


	}

	return data;

}

vdk_scene_loader::ComponentData vdk_scene_loader::SerializerLua::loadComponent(luabridge::LuaRef tableComponent) {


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

		//se crea una tabla para las variables de inicializacion del componente
		luabridge::LuaRef initializationVariables = tableComponent["initializationVariables"];

		std::unordered_map<std::string, vdk_EC::SerializedObject> initVariables;

		for (luabridge::Iterator it(initializationVariables); !it.isNil(); ++it) {

			luabridge::LuaRef var = it.value();

			initVariables[var["name"]] = castTypes(var);

			initVariables[var["name"]].getBasicValue();
			
		}

		data.initVariables = initVariables;

	}

	return data;

}

#pragma endregion

#pragma region Cast

vdk_EC::SerializedObject vdk_scene_loader::SerializerLua::castTypes(luabridge::LuaRef var)
{
	return castTypes(var, 0, var["value"]);
}

vdk_EC::SerializedObject vdk_scene_loader::SerializerLua::castTypes(luabridge::LuaRef var, int typeIndex, luabridge::LuaRef values) {

	//Se establece la key para la busqueda del tipo
	std::string typeFormat = "type" + std::to_string(typeIndex);

	//Se saca el valor del tipo para la comparacion
	std::string type = var[typeFormat];

	if (type == "int") {

		auto value = values.cast<int>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el int del valor inicial: " << var["name"];
		}

	}
	else if (type == "unsigned int") {

		auto value = values.cast<unsigned int>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el unsigned int del valor inicial: " << var["name"];
		}

	}
	else if (type == "float") {

		auto value = values.cast<float>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el float del valor inicial: " << var["name"];
		}

	}
	else if (type == "double") {

		auto value = values.cast<double>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el double del valor inicial: " << var["name"];
		}

	}
	else if (type == "long double") {

		auto value = values.cast<long double>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el long double del valor inicial: " << var["name"];
		}

	}
	else if (type == "long") {

		auto value = values.cast<long>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el long del valor inicial: " << var["name"];
		}

	}
	else if (type == "unsigned long") {

		auto value = values.cast<unsigned long>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el unsigned long del valor inicial: " << var["name"];
		}

	}
	else if (type == "long long") {

		auto value = values.cast<long long>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el long long del valor inicial: " << var["name"];
		}

	}
	else if (type == "unsigned long long") {

		auto value = values.cast<unsigned long long>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el unsigned long long del valor inicial: " << var["name"];
		}

	}
	else if (type == "short") {

		auto value = values.cast<short>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el short del valor inicial: " << var["name"];
		}

	}
	else if (type == "unsigned short") {

		auto value = values.cast<unsigned short>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el unsigned short del valor inicial: " << var["name"];
		}

	}
	else if (type == "bool") {

		auto value = values.cast<bool>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el bool del valor inicial: " << var["name"];
		}

	}
	else if (type == "char") {

		auto value = values.cast<char>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el char del valor inicial: " << var["name"];
		}

	}
	else if (type == "signed char") {

		auto value = values.cast<signed char>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el signed char del valor inicial: " << var["name"];
		}

	}
	else if (type == "unsigned char") {

		auto value = values.cast<unsigned char>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el unsigned char del valor inicial: " << var["name"];
		}

	}
	else if (type == "wchar_t") {

		auto value = values.cast<wchar_t>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el wchar_t del valor inicial: " << var["name"];
		}

	}
	else if (type == "char16_t") {

		auto value = values.cast<char16_t>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el char16_t del valor inicial: " << var["name"];
		}

	}
	else if (type == "char32_t") {

		auto value = values.cast<char32_t>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el char32_t del valor inicial: " << var["name"];
		}

	}
	else if (type == "string") {

		auto value = values.cast<std::string>();

		if (value) {

			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);

			return sObject;

		}
		else {
			std::cout << "no se puedo castear el string del valor inicial: " << var["name"];
		}

	}
	//Es en los tipos complejos donde realmente se usa la recursion, en ellos miramos el tipo secundario e iteramos en los valores, pasandolos como la nueva tabla de value
	else if (type == "vector" || type == "list" || type == "stack" || type == "queue") {

		luabridge::LuaRef vValues = values;

		std::unordered_map<std::string, vdk_EC::SerializedObject> sMap;

		if (!vValues.isTable()) {

			std::cout << "values of vector: " << var["name"] << " are not in a proper table";

		}
		else {

			int i = 0;

			for (luabridge::Iterator it(vValues); !it.isNil(); ++it) {

				sMap[std::to_string(i)] = castTypes(var, typeIndex + 1, it.value());

				i++;

			}

			vdk_EC::SerializedObject sObject(true, std::nullopt, sMap);

			return sObject;

		}

		

	}
	else if (type == "map" || type == "unordered_map") {

		luabridge::LuaRef vValues = values;

		std::unordered_map<std::string, vdk_EC::SerializedObject> sMap;

		if (!vValues.isTable()) {

			std::cout << "values of vector: " << var["name"] << " are not in a proper table";

		}
		else {

			typeIndex++;

			for (luabridge::Iterator it(vValues); !it.isNil(); ++it) {

				if (it.value().isTable()) {

					sMap[it.value()["name"]] = castTypes(var, typeIndex, it.value()["value"]);
				}
				else {

					std::cout << "one of the values of the map " << var["name"] << " does not follow the specific format";

				}

			}

			vdk_EC::SerializedObject sObject(true, std::nullopt, sMap);

			return sObject;

		}

	}
	else if (type == "struct") {

		luabridge::LuaRef vValues = values;

		std::unordered_map<std::string, vdk_EC::SerializedObject> sMap;

		if (!vValues.isTable()) {

			std::cout << "values of vector: " << var["name"] << " are not in a proper table";

		}
		else {

			for (luabridge::Iterator it(vValues); !it.isNil(); ++it) {

				if (it.value().isTable()) {

					sMap[it.value()["name"]] = castTypes(it.value());

				}
				else {

					std::cout << "one of the values of the struct " << var["name"] << " does not follow the specific format";

				}

			}

			vdk_EC::SerializedObject sObject(true, std::nullopt, sMap);

			return sObject;

		}

	}
	else {

		std::cout << "El tipo establecido en la variable " << var["name"] << " no puede ser casteado";

	}

}

#pragma endregion

#pragma region Checkers
bool vdk_scene_loader::SerializerLua::isBasic(std::string type){

	bool basic = false;

	if(type == "int" || type == "unsigned int" || type == "float" || type == "double" || type == "long double" || type == "long"
		|| type == "unsigned long" || type == "long long" || type == "unsigned long long" || type == "short" || type == "unsigned short"
		|| type == "bool" || type == "char" || type == "signed char" || type == "unsigned char" || type == "wchar_t" || type == "char16_t"
		|| type == "char32_t" || type == "string") {

		basic = true;

	}

	return basic;

}
#pragma endregion


