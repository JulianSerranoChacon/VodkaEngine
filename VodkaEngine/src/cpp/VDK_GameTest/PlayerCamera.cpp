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
    float yawAmount = (-context.mouse.relX * _sensitivityX);
    float pitchAmount = (-context.mouse.relY * _sensitivityY);
    // limitamos pitch para evitar flip de camara
    pitchAmount = std::clamp(pitchAmount, -85.0f, 85.0f);

    vdk_Utils::Katernion currentRot = _transform->getAbsoluteRotation();
    
    // aplicar yaw global
    vdk_Utils::Katernion yawRotation(0.0f, yawAmount, 0.0f);
    vdk_Utils::Katernion newRot = (_transform->getAbsoluteRotation() * yawRotation);

    /*
    // aplicar ahora la rotacion local del pitch
    */
    /*
    vdk_Utils::Vektor3 localRight = vdk_Utils::Vektor3(1.0f, 0.0f, 0.0f);
    vdk_Utils::Katernion pitchRotation(pitchAmount, localRight);
    newRot = newRot * pitchRotation;
    */

    if(locked)
        _transform->setAbsoluteRotation(newRot);
}

void PlayerCamera::esc(const vdk_input::Action::ActionContext &context)
{
    if(std::get<bool>(context.pressed))
        locked = getGameObject()->getComponent<vdk_basic_components::CameraComponent>()->toggleLockMouse();
}
