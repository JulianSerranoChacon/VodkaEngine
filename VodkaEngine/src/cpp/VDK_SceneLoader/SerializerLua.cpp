#include "SerializerLua.h"

#include <unordered_map>

#include "lua.hpp"
#include "LuaBridge.h"
#include "Vector.h"

//#include "VDK_Utils/checkML.h"
#include "VDK_Debug/DebugMain.h"
#include "VDK_Utils/VdkException.h"


//usamos std::string, para facilitar la macro
using std::string;

const char* vdk_scene_loader::SerializerLua::_scriptsTableName = "Scripts";


//macro para el casting de tipos
#define LuaTypeCast(typeName)							\
													\
	if (type == #typeName) {							\
													\
		auto value = values.cast<typeName>();			\
													\
		if (value) {								\
													\
			vdk_EC::SerializedObject sObject(true, *value, std::nullopt);\
																		\
			return sObject;\
		}\
		else {\
			throw vdk_Utils::VdkException(("no se puedo castear el " + std::string(#typeName) + " del valor inicial: " + var["name"].tostring()).c_str());\
		}\
\
	}\




#pragma region Constructors/Destructors

vdk_scene_loader::SerializerLua::SerializerLua(){
	


}

vdk_scene_loader::SerializerLua::~SerializerLua()
{


}

#pragma endregion

#pragma region Loads
vdk_scene_loader::SceneData* vdk_scene_loader::SerializerLua::loadScene(const char* sceneRoute){

	//Se carga un estado de lua. se puede usar lua_newstate() para hacer una gestion propia de la memoria pero esto se ve innecesario para este caso
		//En caso de que falte memoria esto devolvera null
	lua_State* L = luaL_newstate();
	SceneData* data = new SceneData; 

	try {
		if (!L) {
			//TODO: lanzar excepcion?
			vdk_debug::warning(vdk_debug::getLoc(), "No hay suficiente memoria para el estado de lua ");
			/*lua_close(L);
			return data;*/
		}

		//se cargan las librerias estandar de lua, esto podria ser omitible para lo que vamos a usar la clase
		luaL_openlibs(L);

		//Se abre el fichero .lua en el estado L creado anteriormente
		if (luaL_dofile(L, sceneRoute) != LUA_OK) {

			const char* error_msg = lua_tostring(L, -1);

			std::string error = std::string("No se ha encontrado el archivo de escena o el formato es invalido , archivo con nombre: ").append(sceneRoute) +
				std::string("\nLua error: ").append(error_msg);
			/*delete data;
			lua_close(L);*/

		throw vdk_Utils::BadLuaFormat(error.c_str());
		}
		else {
			//Se toma la tabla de scene
			luabridge::LuaRef tableScene = luabridge::getGlobal(L, "Scene");


			if (!tableScene.isTable()) {
				delete data;
				lua_close(L);

					throw vdk_Utils::BadLuaFormat("Formato incorrecto en tabla de escena en archivo lua");
			}
			else {


				//ejecutamos los scripts que esten indicados en la escena
				executeScripts(L);

				//Tomamos de la tabla de escena la tabla de entidades
				luabridge::LuaRef tableGameObjects = tableScene["GameObjects"];


				if (!tableGameObjects.isTable()) {
					/*delete data;
					lua_close(L);*/

					throw vdk_Utils::BadLuaFormat("Formato incorrecto en tabla de GameObjects en archivo lua");

				}
				else {

					//Se crea un vector de GameObjects
					std::vector<vdk_scene_loader::GameObjectData> gameObjects;

					//Al tener keys en palabras hay que usar iterator en la tabla, no se puede poner el index
					for (luabridge::Iterator it(tableGameObjects); !it.isNil(); ++it) {

					gameObjects.push_back(loadEntity(it.value()));
					vdk_debug::log(vdk_debug::getLoc(), "objeto cargado: {}", gameObjects.back().name);

					}

					data->gameObjects = gameObjects;

				}

			}
		}

	}
	//con los refs y todo, tenemos q esperar a salir de ambito para q se destruyan
	//asiq si da alguna clase de excepci�n, la gesti�n de memoria se tiene q hacer aqui
	//para no dejar memory leaks ni dar errores en ejecuci�n
	catch (vdk_Utils::VdkException e) {
		lua_close(L);
		if(data != nullptr)
			delete data;
		throw;
	}

	//cerrar las MV de lua
	lua_close(L);


	vdk_debug::log(vdk_debug::getLoc(), "escena deserializada");

	return data;
	

	
	
}

vdk_scene_loader::GameObjectData vdk_scene_loader::SerializerLua::loadEntity(luabridge::LuaRef tableEntity){

	
	GameObjectData data;

	if (!tableEntity.isTable()) {
		throw vdk_Utils::BadLuaFormat( "La entidad no es una tabla en el archivo lua" );
	}
	else {

		//En todas estas es necesario hacer una comprobacion del resultado de tableEntity ya que este no lanza excepcion sino que devuelve un TypeResult vacio o lleno
		//Dependiendo de si el casteo a sido correcto o no
		auto name = tableEntity["name"].cast<std::string>();

		if (name) {
			data.name = *name;
		}
		else {
			throw vdk_Utils::BadLuaFormat( "El nombre de la entidad no pudo castearse a string" );
		}

		auto isActive = tableEntity["isActive"].cast<bool>();

		if (isActive) {
			data.isActive = *isActive;
		}
		else {
			throw vdk_Utils::BadLuaFormat( "El valor isActive de la entidad no pudo castearse a bool" );
		}

		auto id = tableEntity["id"].cast<int>();

		if (id) {
			if (_entityIds.count(*id) == 0) {
				data.id = *id;
				_entityIds[*id] = true;
			}
			else{
				throw vdk_Utils::BadLuaFormat("El id de la entidad esta repetido");
			}
		}
		else {
			throw vdk_Utils::BadLuaFormat("El id de la entidad no pudo castearse a int" );
		}

		//se crea la tabla de componentes
		luabridge::LuaRef tableComponents = tableEntity["Components"];

		if (!tableComponents.isTable()) {
			throw vdk_Utils::BadLuaFormat("Formato incorrecto en tabla de componentes en archivo lua, debe ser una tabla" );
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
		throw vdk_Utils::BadLuaFormat( "El componente no es una tabla en el archivo lua" );
	}
	else {

		auto className = tableComponent["className"].cast<std::string>();

		if (className) {
			data.className = *className;
		}
		else {
			throw vdk_Utils::BadLuaFormat( "El nombre de la clase del componente no pudo castearse a string" );
		}

		auto isEnable = tableComponent["isEnable"].cast<bool>();

		if (isEnable) {
			data.isEnable = *isEnable;
		}
		else {
			throw vdk_Utils::BadLuaFormat( "El valor isEnable del componente no pudo castearse a bool" );
		}

		auto id = tableComponent["id"].cast<int>();

		if (id) {
			if (_componentIds.count(*id) == 0) {
				data.id = *id;
				_componentIds[*id] = true;
			}
			else {
				throw vdk_Utils::BadLuaFormat("El id del componente esta repetido");
			}
		}
		else {
			throw vdk_Utils::BadLuaFormat( "El id del componente no pudo castearse a int" );
		}

		//se crea una tabla para las variables de inicializacion del componente
		luabridge::LuaRef initializationVariables = tableComponent["initializationVariables"];

		std::unordered_map<std::string, vdk_EC::SerializedObject> initVariables;

		for (luabridge::Iterator it(initializationVariables); !it.isNil(); ++it) {
			try {

			luabridge::LuaRef var = it.value();

			std::string name = var["name"];

			initVariables[name] = castTypes(var);

			initVariables[name].getBasicValue();
			}
			catch (std::exception e) {
				throw vdk_Utils::BadLuaFormat( ("Formato de un atributo de " + className.value() + " invalido").c_str() );
			}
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
	try {

	//Se establece la key para la busqueda del tipo
	std::string typeFormat = "type" + std::to_string(typeIndex);

	//Se saca el valor del tipo para la comparacion
	std::string type = var[typeFormat];

	//Es en los tipos complejos donde realmente se usa la recursion, en ellos miramos el tipo secundario e iteramos en los valores, pasandolos como la nueva tabla de value
	if (type == "vector" || type == "list" || type == "stack" || type == "queue") {

		luabridge::LuaRef vValues = values;

		std::unordered_map<std::string, vdk_EC::SerializedObject> sMap;

		if (!vValues.isTable()) {
			throw vdk_Utils::BadLuaFormat( ("values of vector: " + var["name"].tostring() +
										   " are not in a proper table").c_str());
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
			throw vdk_Utils::BadLuaFormat( ("values of vector: " + var["name"].tostring() +
										   " are not in a proper table").c_str() );
		}
		else {

			typeIndex++;

			for (luabridge::Iterator it(vValues); !it.isNil(); ++it) {

				if (it.value().isTable()) {

					sMap[it.value()["name"]] = castTypes(var, typeIndex, it.value()["value"]);
				}
				else {
					throw vdk_Utils::BadLuaFormat( ("one of the values of the map " + var["name"].tostring() + " does not follow the specific format").c_str());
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
			throw vdk_Utils::BadLuaFormat( ("values of vector: " + var["name"].tostring() +
										   " are not in a proper table").c_str());
		}
		else {

			for (luabridge::Iterator it(vValues); !it.isNil(); ++it) {

				if (it.value().isTable()) {

					sMap[it.value()["name"]] = castTypes(it.value());

				}
				else {
					throw vdk_Utils::BadLuaFormat( ("one of the values of the struct " + 
												   var["name"].tostring() + " does not follow the specific format").c_str());
				}

			}

			vdk_EC::SerializedObject sObject(true, std::nullopt, sMap);

			return sObject;

		}

	}
	else {

			LuaTypeCast(int)
		else LuaTypeCast(unsigned int)
		else LuaTypeCast(float)
		else LuaTypeCast(double)
		else LuaTypeCast(long double)
		else LuaTypeCast(long)
		else LuaTypeCast(unsigned long)
		else LuaTypeCast(long long)
		else LuaTypeCast(unsigned long long)
		else LuaTypeCast(short)
		else LuaTypeCast(unsigned short)
		else LuaTypeCast(bool)
		else LuaTypeCast(char)
		else LuaTypeCast(signed char)
		else LuaTypeCast(unsigned char)
		else LuaTypeCast(wchar_t)
		else LuaTypeCast(char16_t)
		else LuaTypeCast(char32_t)
		else LuaTypeCast(string) 
		else {
			throw vdk_Utils::BadLuaFormat( ("No es posible castear el tipo de la variable: " + var["name"].tostring()).c_str() );
		}

	}
	}
	catch (luabridge::BadExpectedAccess<void> e) {
		throw vdk_Utils::BadLuaFormat("Se intento acceder a un valor no valido");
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
void vdk_scene_loader::SerializerLua::executeScripts(lua_State* L)
{
	//Se toma la tabla de scene
	luabridge::LuaRef scriptsList = luabridge::getGlobal(L, _scriptsTableName);


	if (scriptsList.isNil()) {
		vdk_debug::warning(vdk_debug::getLoc(), "No se encontro ningun script que ejecutar");
	}
	else {

		for (luabridge::Iterator it(scriptsList); !it.isNil(); ++it) {

			vdk_debug::log(vdk_debug::getLoc(), "Ejecutando {}", it.value().tostring());
			
			if (luaL_dofile(L, it.value().tostring().c_str()) != LUA_OK) {
				
				const char* error_msg = lua_tostring(L, -1);

				std::string error = std::string("Error al ejecutal el script , archivo con nombre: ").
					append(it.value().tostring().c_str()) +
					std::string("\nLua error: ").append(error_msg);

				vdk_debug::error(error);
			}
		}

	}
}
#pragma endregion


