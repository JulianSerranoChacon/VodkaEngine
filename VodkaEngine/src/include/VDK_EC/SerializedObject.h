#pragma once
 
#ifndef SERIALIZED_OBJECT_H
#define SERIALIZED_OBJECT_H

#include <string>
#include <variant>
#include <unordered_map>
#include <optional>

#include "Defs.h"

namespace vdk_scene_loader {
	class FileLoader;
}

namespace vdk_EC {


VDK_API class SerializedObject {


public:

	using BasicTypes = std::variant<
		bool, char, signed char, unsigned char, wchar_t,
		char16_t, char32_t,
		short, unsigned short, int, unsigned int,
		long, unsigned long, long long, unsigned long long,
		float, double, long double, std::string>;

	using AttributesMap = std::unordered_map<std::string, SerializedObject>;

	SerializedObject();

	~SerializedObject() {};



	inline bool isBasicType() const {
		return basic;
	}

	inline std::optional<BasicTypes> const& getBasicValue() const {
		return value;
	}

	inline std::optional<AttributesMap> const& getMap() const {
		return map;
	}
	
	

private:

	//constructor privado, solo el cargador de escenas puede crearlos
	SerializedObject(bool basic, std::optional<BasicTypes> value, std::optional<AttributesMap> map);

	//constructor privado, solo el cargador de escenas puede crearlos
	SerializedObject(bool basic, std::optional<BasicTypes> value);

	//constructor privado, solo el cargador de escenas puede crearlos
	SerializedObject(bool basic, std::optional<AttributesMap> map);

	//si el valor es un tipo basico o no
	bool basic;

	//el valor si es un tipo basico
	std::optional<BasicTypes> value;

	//atributos de un dato complejo
	std::optional<AttributesMap> map;

public:

	friend class vdk_scene_loader::FileLoader;

};






}











#endif // !SERIALIZED_OBJECT_H
