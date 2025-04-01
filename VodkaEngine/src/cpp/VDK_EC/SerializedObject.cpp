#pragma once

#include "SerializedObject.h"



namespace vdk_EC {
	SerializedObject::SerializedObject()
		:basic(false){



	}
	SerializedObject::SerializedObject(bool basic, std::optional<BasicTypes> valueAux, std::optional<AttributesMap> map)
	:basic(basic), _value(valueAux), _map(map){ //implementar move semantics?


	}

}

