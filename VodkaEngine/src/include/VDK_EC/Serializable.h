#pragma once

#ifndef SERIALIZABLE_H
#define SERIALIZABLE_H

#include "Defs.h"

#include "SerializedObject.h"


namespace vdk_EC {

class Scene;

//interfaz para clases que sean serializables

VDK_API class Serializable {


protected:
	
	//solo deberia ser llamado por scene
	virtual void initSerializedFields(std::unordered_map<std::string,SerializedObject> map) {};



	//para que scene pueda llamarlo
	friend Scene;

};


}






#endif // !SERIALIZABLE_H
