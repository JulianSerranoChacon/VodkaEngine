#pragma once

#include "SerializedObject.h"



namespace vdk_EC {
	SerializedObject::SerializedObject()
		:basic(true){



	}
	SerializedObject::SerializedObject(bool basic, std::optional<BasicTypes> value, std::optional<AttributesMap> map)
	:basic(basic), value(value),map(map) //implementar move semantics?
{

}

SerializedObject::SerializedObject(bool basic, std::optional<BasicTypes> value)
	:basic(basic), value(value) //implementar move semantics?
{

}



}

