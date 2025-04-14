#include "BasicComponentsMain.h"

#include "VDK_EC/ComponentFactory.h"
#include "VDK_EC/EC_Main.h"
#include "RigidBody.h"
#include "Collider.h"
#include <iostream>

#include "VDK_BasicComponents/CameraComponent.h"
#include "VDK_BasicComponents/LightComponent.h"
#include "VDK_BasicComponents/SoundEmitter.h"
#include "VDK_BasicComponents/AudioListener.h"
#include "VDK_BasicComponents/RenderObject.h"
#include "VDK_Debug/DebugMain.h"
#include "VDK_EC/Transform.h"
#include "VDK_GameTest/TestComponent.h"
#include "VDK_Input/InputManager.h"
#include "VDK_BasicComponents/UserComponentTest.h"


namespace vdk_basic_components
{
    void helloBasicComponents()
    {
        vdk_debug::log("Hello from BasicComponents module !!!");
    }

    void registerEngineComponents()
    {
        //componentes de EC
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_EC::MyComponent>();
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_EC::Transform>();

        //componentes de render
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::RenderObject>();
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::CameraComponent>();
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::LightComponent>();

        //componentes de sonido
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::SoundEmitter>();
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::AudioListener>();

        //componentes de fisica
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_physics::Collider>();
		vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_physics::RigidBody>();

        //componentes de prueba 
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::UserComponentTest>();
        
    }
} // namespace vdk_basic_components
