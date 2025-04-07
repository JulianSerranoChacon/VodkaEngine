#pragma once

#ifndef SERIALIZABLE_H
#define SERIALIZABLE_H

#include "Defs.h"

#include "SerializedObject.h"

#include <type_traits>
#include <stdexcept>
//#include "../VDK_Utils/checkML.h"

namespace vdk_EC {

class Scene;

/**
* @class Serializable
* @brief interfaz para clases que sean serializables 
* 
* Todos los componentes heredan de esta clase
* Si el usuario quiere declarar structs propios que sean serializables, debe hacer que hereden de esta clase
*/
VDK_API class Serializable {


protected:
	
	//solo deberia ser llamado por scene

	/**
	* @brief metodo que inicializa todos los campos serializados
	* 
	* El usario debe implementar este metodo en cada componente que necesite tener datos serializados
	* 
	* @param map Mapa (nombreVariable/SerializedObject) con los datos para inizializar cada atributo de la clase
	*/
	virtual void initSerializedFields(std::unordered_map<std::string,SerializedObject> const& map) {};


	template<typename T>
	T getValue(std::unordered_map<std::string, SerializedObject> map, std::string variableName) {

		auto it = map.find(variableName);

		if (it != map.end()) { //si la variable existe

			//si estamos accediendo a un map
			if constexpr (std::is_same< T, std::unordered_map<std::string, SerializedObject> >::value) {

				try {
					T val = (it->second.getMap().value());
					return val;
				}
				catch (const std::bad_optional_access& e) {//si no hay un map con ese nombre

					std::string errMsg = "Error obteniendo valor de datos serializados, tipo invalido en variable con nombre: " +
						variableName + " de tipo: " + typeid(T).name() + "\n Error msg from std::bad_variant_access: " + std::string(e.what());

					throw new std::runtime_error(errMsg.c_str());
				}
			}
			else { //si estamos accediendo a un BasicValue


				try {
					T val = std::get<T>(it->second.getBasicValue().value());
					return val;
				}
				catch (const std::bad_variant_access& e) { //si el tipo es incorrecto, lanzar un error

					std::string errMsg = "Error obteniendo valor de datos serializados, tipo invalido en variable con nombre: " +
						variableName + " de tipo: " + typeid(T).name() + "\n Error msg from std::bad_variant_access: " + std::string(e.what());

					throw new std::runtime_error(errMsg.c_str());
				}
			}
		}
		else { //si el nombre no existe, lanzar un error

			std::string errMsg = "Error obteniendo valor de datos serializados, no encontrada variable con nombre: " +
				variableName;

			throw new std::runtime_error(errMsg.c_str());
		}


	}

	//para que scene pueda llamarlo
	friend Scene;
};


}






#endif // !SERIALIZABLE_H
