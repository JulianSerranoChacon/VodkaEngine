#pragma once
 
#ifndef SERIALIZED_OBJECT_H
#define SERIALIZED_OBJECT_H

#include <string>
#include <variant>
#include <unordered_map>
#include <optional>

#include "VDK_Utils/VdkException.h"


namespace vdk_scene_loader {
	class SerializerLua;
}

namespace vdk_EC {

/**
* @class SerializedObject
* @brief representa un objeto serializable, el cual puede ser un valor simple(tipo basico) o un valor compuesto (tipoDeclarado por el usuario)
* 
* En el caso de ser un valor compuesto, lo que almacena es un Map (nombreVariable/SerializedObject), 
* para poder acceder a los campos del valor compuesto
*/
VDK_API class SerializedObject {


public:

	/**
	* @brief todos los tipos basicos que soporta la clase, se usan para el variant del valor basico
	*/
	using BasicTypes = std::variant<
		bool, char, signed char, unsigned char, wchar_t,
		char16_t, char32_t,
		short, unsigned short, int, unsigned int,
		long, unsigned long, long long, unsigned long long,
		float, double, long double, std::string>;

	using AttributesMap = std::unordered_map<std::string, SerializedObject>;

	VDK_API SerializedObject();

	VDK_API ~SerializedObject() {};


	/**
	* @brief devuelve si es un tipo basico (cualquiera de los definidos en BasicTypes)
	*/
	inline bool isBasicType() const {
		return basic;
	}

	/**
	* @brief devuelve el valo basico de este objeto, si tiene un tipo basico, sino devuelve std::nullopt
	* 
	* Se devuelve un std::optional , el cual puede tener o no un valor asignado
	*/
	inline std::optional<BasicTypes> const& getBasicValue() const {
		return _value;
	}

	/**
	* @brief devuelve el mapa de valores compuestos de este objeto, si lo tiene, sino devuelve std::nullopt
	* 
	* Se devuelve un std::optional , el cual puede tener o no un valor asignado
	*/
	inline std::optional<AttributesMap> const& getMap() const {
		return _map;
	}
	

	//de momento se deja pero se desaconseja su uso,probablemente se quite en el futuro
	//en su lugar usar getValue<T>() definido en Serializable
	template<typename T>
	inline T getCastedBasicValue() const {
		try
		{
			if (basic) {
				return std::get<T>(_value.value());
			}
			else
				return 0;
		}
		catch (std::bad_variant_access e) 
		{
			throw vdk_Utils::VdkException(("Error al castear el valor al tipo "  + std::string(e.what())).c_str());
			return 0;
		}
		
	}
	

private:

	//constructor privado, solo el cargador de escenas puede crearlos
	VDK_API SerializedObject(bool basic, std::optional<BasicTypes> value, std::optional<AttributesMap> map);

	//si el valor es un tipo basico o no
	bool basic;

	//el valor si es un tipo basico
	std::optional<BasicTypes> _value;

	//atributos de un dato complejo
	std::optional<AttributesMap> _map;

public:

	friend class vdk_scene_loader::SerializerLua;

};






}











#endif // !SERIALIZED_OBJECT_H
