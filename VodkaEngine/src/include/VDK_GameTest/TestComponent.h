#pragma once

#ifndef TEST_COMPONENT_H
#define TEST_COMPONENT_H


#include "VDK_EC/Component.h"

//clase para testear el ciclo de juego
class TestComponent : public vdk_EC::Component {

	void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map) override;

	void update() override;


	
};



#endif // !TEST_COMPONENT_H
