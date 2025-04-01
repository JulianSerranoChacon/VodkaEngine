#pragma once
#include "TestComponent.h"
#include <iostream>

#include "VDK_Input/InputManager.h"


//metodos con cout para testear funcionamiento basico

void TestComponent::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map)
{
	std::cout << "Se llama a initSerializedFiedls" << std::endl;

}

void TestComponent::onEnable()
{
    auto inputManager = vdk_input::InputManager::getInstance();

	//inputManager->getAction("LefStick");

    bindActionToFunc(*inputManager->getAction("LefStick"), &TestComponent::getAction, this);

}

void TestComponent::update()
{
	std::cout << "TestComponent update" << std::endl;

}

void TestComponent::getAction(const vdk_input::Action::ActionContext& context)
{

}