#include "PlayerCamera.h"

#include <iostream>
#include <algorithm>

#include "VDK_Input/InputManager.h"
#include "VDK_Debug/DebugMain.h"
#include "VDK_EC/Scene.h"
#include "VDK_BasicComponents/CameraComponent.h"
#include "VDK_Utils/Katernion.h"
#include "VDK_Utils/Vektor.h"
#include "VDK_EC/Transform.h"


void PlayerCamera::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{
    auto iterator = map.find("sensitivityX");
    if(iterator != map.end())
        _sensitivityX = (iterator->second.getCastedBasicValue<float>());
    else
        throw new std::runtime_error("Error creando PlayerCamera, no hay valor de sensitivityX");

}

void PlayerCamera::onEnable()
{
    bindInputActionToFunc("Look", &PlayerCamera::look, this);
    bindInputActionToFunc("Esc", &PlayerCamera::esc, this);
}

void PlayerCamera::onDisable()
{
    unbindInputActionToFunc("Look", &PlayerCamera::look, this);
    unbindInputActionToFunc("Esc", &PlayerCamera::esc, this);
}

void PlayerCamera::awake()
{
    _transform = getGameObject()->getComponent<vdk_EC::Transform>();
    locked = getGameObject()->getComponent<vdk_basic_components::CameraComponent>()->toggleLockMouse();
}

void PlayerCamera::update()
{
    
}

void PlayerCamera::look(const vdk_input::Action::ActionContext &context)
{
    float yawAmount = (-context.mouse.relX * _sensitivityX);

    vdk_Utils::Katernion currentRot = _transform->getAbsoluteRotation();
    
    // aplicar yaw global
    vdk_Utils::Katernion yawRotation(0.0f, yawAmount, 0.0f);
    vdk_Utils::Katernion newRot = (_transform->getAbsoluteRotation() * yawRotation);

    if(locked)
        _transform->setAbsoluteRotation(newRot);
}

void PlayerCamera::esc(const vdk_input::Action::ActionContext &context)
{
    if(std::get<bool>(context.pressed))
        locked = getGameObject()->getComponent<vdk_basic_components::CameraComponent>()->toggleLockMouse();
}
