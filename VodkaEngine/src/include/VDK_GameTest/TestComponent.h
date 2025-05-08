#pragma once

#ifndef TEST_COMPONENT_H
#define TEST_COMPONENT_H

#include "VDK_EC/Component.h"

#include "VDK_Input/Action.h"

//clase para testear el ciclo de juego
class TestComponent : public vdk_EC::Component {

	void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map) override;

	void onEnable() override;

	void onDisable() override;

	void update() override;

	void testRaycast(const vdk_input::Action::ActionContext& context);

	void getAction(const vdk_input::Action::ActionContext &context);

};



#endif // !TEST_COMPONENT_H
