#include "BasicComponentsMain.h"

#include <iostream>
#include "VDK_EC/ComponentFactory.h"
#include "RigidBody.h"
#include "Collider.h"
#include <iostream>

#include "VDK_GameTest/TestComponent.h"
#include "VDK_EC/Transform.h"
#include "VDK_BasicComponents/RenderObject.h"
#include "VDK_BasicComponents/CameraComponent.h"
#include "VDK_BasicComponents/LightComponent.h"
#include "VDK_BasicComponents/ImageComponent.h"
#include "VDK_BasicComponents/ButtonComponent.h"
#include "VDK_BasicComponents/SliderComponent.h"
#include "VDK_BasicComponents/TextComponent.h"
#include "VDK_BasicComponents/RenderObject.h"
#include "VDK_Debug/DebugMain.h"
#include "VDK_EC/Transform.h"
#include "VDK_GameTest/TestComponent.h"
#include "VDK_Input/InputManager.h"


namespace vdk_basic_components
{

    void registerEngineComponents()
    {
        //componentes de EC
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

        //componentes de UI
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::ImageComponent>();
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::ButtonComponent>();
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::SliderComponent>();
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::TextComponent>();
        
    }
}

