#pragma once

#ifndef USER_COMPONENT_TEST_H
#define USER_COMPONENT_TEST_H



#include "VDK_EC/Component.h"
#include <map>



class UserComponentTest : public vdk_EC::Component
{
public:

	void awake() override;

	void start() override;

	void update() override;

	void onDestroy() override;

	void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map) override;

	virtual Component* clone() const override {
		return new UserComponentTest(*this);
	}

private:

	Reference<vdk_EC::GameObject>* _testReference = nullptr;

	std::map<std::string, int> _mapExample;

};



#endif

