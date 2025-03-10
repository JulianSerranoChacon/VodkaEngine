#pragma once

#ifndef SERIALIZABLE_H
#define SERIALIZABLE_H

#include "Defs.h"

#include "SerializedObject.h"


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



	//para que scene pueda llamarlo
	friend Scene;
};


}






#endif // !SERIALIZABLE_H
