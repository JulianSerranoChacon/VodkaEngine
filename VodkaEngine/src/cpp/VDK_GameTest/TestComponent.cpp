#pragma once
#include "TestComponent.h"


#include <iostream>

//metodos con cout para testear funcionamiento basico

void TestComponent::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map)
{
	std::cout << "Se llama a initSerializedFiedls" << std::endl;

}

void TestComponent::update()
{
	//std::cout << "TestComponent update" << std::endl;

}
