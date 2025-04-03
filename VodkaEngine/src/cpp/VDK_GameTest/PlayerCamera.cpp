#include "PlayerCamera.h"

#include <iostream>

#include "VDK_Input/InputManager.h"
#include "VDK_Debug/DebugMain.h"
#include "VDK_EC/Scene.h"
#include "VDK_BasicComponents/CameraComponent.h"
#include "VDK_EC/Transform.h"
#include "VDK_Utils/Katernion.h"


void PlayerCamera::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{


}

void PlayerCamera::onEnable()
{
    lookActionIt = vdk_input::InputManager::getInstance()
        ->getAction("Look")
        ->suscribe(std::bind(&PlayerCamera::look, this, std::placeholders::_1));
    escActionIt = vdk_input::InputManager::getInstance()
        ->getAction("Escape")
        ->suscribe(std::bind(&PlayerCamera::esc, this, std::placeholders::_1));


    locked = getGameObject()->getComponent<vdk_basic_components::CameraComponent>()->toggleLockMouse();
}

void PlayerCamera::onDisable()
{
    vdk_input::InputManager::getInstance()->getAction("Look")->unsuscribe(lookActionIt);
    vdk_input::InputManager::getInstance()->getAction("Escape")->unsuscribe(escActionIt);
}

void PlayerCamera::awake()
{
    _transform = getGameObject()->getComponent<vdk_EC::Transform>();
}

void PlayerCamera::update()
{

}

void PlayerCamera::look(const vdk_input::Action::ActionContext &context)
{
    vdk_Utils::Katernion yaw =
        vdk_Utils::Katernion((-context.mouse.relY * _sensitivityY), vdk_Utils::Vektor3(1, 0, 0));
    vdk_Utils::Katernion pitch = 
        vdk_Utils::Katernion((-context.mouse.relX * _sensitivityX), vdk_Utils::Vektor3(0, 1, 0));

    vdk_Utils::Katernion newRot = (yaw * _transform->getAbsoluteRotation()) * pitch;

    if(locked)
        _transform->setAbsoluteRotation(newRot);
}

void PlayerCamera::esc(const vdk_input::Action::ActionContext &context)
{
    if(std::get<bool>(context.pressed))
        locked = getGameObject()->getComponent<vdk_basic_components::CameraComponent>()->toggleLockMouse();
}
