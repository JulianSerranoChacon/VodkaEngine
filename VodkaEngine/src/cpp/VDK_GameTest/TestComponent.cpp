#pragma once
#include "TestComponent.h"


#include <iostream>

//metodos con cout para testear funcionamiento basico

void TestComponent::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map)
{
    //vdk_debug::log("Se llama a initSerializedFiedls");
}


void TestComponent::update()
{
	//std::cout << "TestComponent update" << std::endl;

}

void TestComponent::getAction(const vdk_input::Action::ActionContext& context)
{

}
