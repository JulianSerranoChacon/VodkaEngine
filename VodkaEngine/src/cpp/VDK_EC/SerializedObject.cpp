#pragma once

#include "SerializedObject.h"



namespace vdk_EC {
	SerializedObject::SerializedObject()
		:basic(false){



	}
	SerializedObject::SerializedObject(bool basic, std::optional<BasicTypes> valueAux, std::optional<AttributesMap> map)
	:basic(basic), value(valueAux), map(map){ //implementar move semantics?


	}


}

