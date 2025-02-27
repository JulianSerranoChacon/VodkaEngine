#pragma once

#include "SerializableObject.h"



namespace vdk_EC {


SerializableObject::SerializableObject(bool basic, std::optional<BasicTypes> value, std::optional<AttributesMap> map)
	:basic(basic), value(value),map(map) //implementar move semantics?
{

}



}

