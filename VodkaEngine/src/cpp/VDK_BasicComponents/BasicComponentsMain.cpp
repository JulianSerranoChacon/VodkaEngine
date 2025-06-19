#include "BasicComponentsMain.h"

#include "VDK_EC/ComponentFactory.h"

#include "VDK_EC/Transform.h"
#include "VDK_BasicComponents/Collider.h"
#include "VDK_BasicComponents/Rigidbody.h"
#include "VDK_BasicComponents/RenderObject.h"
#include "VDK_BasicComponents/CameraComponent.h"
#include "VDK_BasicComponents/LightComponent.h"
#include "VDK_BasicComponents/ImageComponent.h"
#include "VDK_BasicComponents/ButtonComponent.h"
#include "VDK_BasicComponents/SliderComponent.h"
#include "VDK_BasicComponents/TextComponent.h"
#include "VDK_BasicComponents/SoundEmitter.h"
#include "VDK_BasicComponents/AudioListener.h"

#define REGISTER_COMPONENT(T) vdk_EC::ComponentFactory::getInstance()->registerComponent<T>()
#define UNREGISTER_COMPONENT(T) vdk_EC::ComponentFactory::getInstance()->unregisterComponent<T>()

namespace vdk_basic_components
{

    void registerEngineComponents()
    {
        //componentes de EC
        REGISTER_COMPONENT(vdk_EC::Transform);
        //vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_EC::Transform>();

        //componentes de render
        REGISTER_COMPONENT(vdk_basic_components::RenderObject);
        REGISTER_COMPONENT(vdk_basic_components::CameraComponent);
        REGISTER_COMPONENT(vdk_basic_components::LightComponent);
        /*vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::RenderObject>();
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::CameraComponent>();
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::LightComponent>();*/

        //componentes de sonido
        REGISTER_COMPONENT(vdk_basic_components::SoundEmitter);
        REGISTER_COMPONENT(vdk_basic_components::AudioListener);
        /*vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::SoundEmitter>();
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::AudioListener>();*/

        //componentes de fisica
        REGISTER_COMPONENT(vdk_physics::Collider);
        REGISTER_COMPONENT(vdk_physics::RigidBody);
        /*vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_physics::Collider>();
		vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_physics::RigidBody>();*/

        //componentes de UI
        REGISTER_COMPONENT(vdk_basic_components::ImageComponent);
        REGISTER_COMPONENT(vdk_basic_components::ButtonComponent);
        REGISTER_COMPONENT(vdk_basic_components::SliderComponent);
        REGISTER_COMPONENT(vdk_basic_components::TextComponent);
        /*vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::ImageComponent>();
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::ButtonComponent>();
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::SliderComponent>();
        vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_basic_components::TextComponent>();*/
        
    }
    void unregisterEngineComponents()
    {
        //componentes de EC
        UNREGISTER_COMPONENT(vdk_EC::Transform);
        /*vdk_EC::ComponentFactory::getInstance()->unregisterComponent<vdk_EC::Transform>();*/

        //componentes de render
        UNREGISTER_COMPONENT(vdk_basic_components::RenderObject);
        UNREGISTER_COMPONENT(vdk_basic_components::CameraComponent);
        UNREGISTER_COMPONENT(vdk_basic_components::LightComponent);
        /*vdk_EC::ComponentFactory::getInstance()->unregisterComponent<vdk_basic_components::RenderObject>();
        vdk_EC::ComponentFactory::getInstance()->unregisterComponent<vdk_basic_components::CameraComponent>();
        vdk_EC::ComponentFactory::getInstance()->unregisterComponent<vdk_basic_components::LightComponent>();*/

        //componentes de sonido
        UNREGISTER_COMPONENT(vdk_basic_components::SoundEmitter);
        UNREGISTER_COMPONENT(vdk_basic_components::AudioListener);
        /*vdk_EC::ComponentFactory::getInstance()->unregisterComponent<vdk_basic_components::SoundEmitter>();
        vdk_EC::ComponentFactory::getInstance()->unregisterComponent<vdk_basic_components::AudioListener>();*/

        //componentes de fisica
        UNREGISTER_COMPONENT(vdk_physics::Collider);
        UNREGISTER_COMPONENT(vdk_physics::RigidBody);
        /*vdk_EC::ComponentFactory::getInstance()->unregisterComponent<vdk_physics::Collider>();
        vdk_EC::ComponentFactory::getInstance()->unregisterComponent<vdk_physics::RigidBody>();*/

        //componentes de UI
        UNREGISTER_COMPONENT(vdk_basic_components::ImageComponent);
        UNREGISTER_COMPONENT(vdk_basic_components::ButtonComponent);
        UNREGISTER_COMPONENT(vdk_basic_components::SliderComponent);
        UNREGISTER_COMPONENT(vdk_basic_components::TextComponent);
        /*vdk_EC::ComponentFactory::getInstance()->unregisterComponent<vdk_basic_components::ImageComponent>();
        vdk_EC::ComponentFactory::getInstance()->unregisterComponent<vdk_basic_components::ButtonComponent>();
        vdk_EC::ComponentFactory::getInstance()->unregisterComponent<vdk_basic_components::SliderComponent>();
        vdk_EC::ComponentFactory::getInstance()->unregisterComponent<vdk_basic_components::TextComponent>();*/

    }
}

