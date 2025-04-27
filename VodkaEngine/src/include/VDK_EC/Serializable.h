#pragma once

#ifndef SERIALIZABLE_H
#define SERIALIZABLE_H

#include "Defs.h"

#include "SerializedObject.h"

#include <stdexcept>
//#include "../VDK_Utils/checkML.h"

#include "VDK_Utils/Vektor.h"
#include "VDK_Utils/Katernion.h"



namespace vdk_EC {

class Scene;
class VDK_Object;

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
	* Este metodo esta pensado para solo asignar valores de campos serializados, no se debe llamar a funciones como
	* instantiate, destroy, o cambiar objetos de escena, si se hace puede causar errores o comportamiento inesperado
	* 
	* @param map Mapa (nombreVariable/SerializedObject) con los datos para inizializar cada atributo de la clase
	*/
	virtual void initSerializedFields(std::unordered_map<std::string,SerializedObject> const& map) {};


	template<typename T>
	T getValue(std::unordered_map<std::string, SerializedObject> map, std::string variableName) const {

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

			throw vdk_Utils::VdkException(errMsg.c_str());
		}


	}



	/*
	* @brief devuelve un puntero al vdk_object con el nombre de variable indicado
	* 
	* Metodo auxiliar para falicitar la inicializacion de variables serializadas, cuando serializamos una referencia
	* a un GameObject o a un Component, su valor es guardado como un UID, este metodo se encarga de obtener el UID
	* de la referencia y buscar dicha referencia en la escena indicada
	*/
	VDK_API VDK_Object* getReference(std::unordered_map<std::string, SerializedObject> map, std::string variableName,const Scene* scene) const;


	/*
	* @brief devuelve un puntero a un prefab, pensado para usarse solo con referencias constantes
	* 
	* 
	*/
	VDK_API  VDK_Object* getPrefabReference(std::unordered_map<std::string, SerializedObject> map, std::string variableName) const ;



	/**
	* @brief devuelve el Vektor3 asociado a la variable indicada, gestionando los posibles errores que pudieran ocurrir al leer los datos
	*/
	VDK_API vdk_Utils::Vektor3 getVektor3(std::unordered_map<std::string, SerializedObject> map, std::string variableName) const ;

	/**
	* @brief devuelve el Katernion asociado a la variable indicada, gestionando los posibles errores que pudieran ocurrir al leer los datos
	*/
	VDK_API vdk_Utils::Katernion getKaternion(std::unordered_map<std::string, SerializedObject> map, std::string variableName) const ;


	//para que scene pueda llamarlo
	friend Scene;
};


}

#endif // !SERIALIZABLE_H
