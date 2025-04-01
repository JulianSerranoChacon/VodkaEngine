#include "BasicComponentsMain.h"

#include <iostream>
#include "VDK_EC/ComponentFactory.h"
#include "VDK_EC/EC_Main.h"

#include "VDK_GameTest/TestComponent.h"
#include "VDK_EC/Transform.h"
#include "VDK_BasicComponents/RenderObject.h"
#include "VDK_BasicComponents/CameraComponent.h"
#include "VDK_BasicComponents/LightComponent.h"
#include "VDK_BasicComponents/SoundEmitter.h"

namespace vdk_basic_components {


	void helloBasicComponents()
	{
		std::cout << "Hello from BasicComponents module !!!" << std::endl;
	}

	void registerEngineComponents()
	{
		vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_EC::MyComponent>();
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_EC::Transform>();
		vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::RenderObject>();
		vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::CameraComponent>();
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::LightComponent>();
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::SoundEmitter>();
	}
}