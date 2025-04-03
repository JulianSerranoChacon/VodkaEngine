#include "PlayerMovement.h"

#include <iostream>

#include "VDK_Input/InputManager.h"
#include "VDK_EC/Transform.h"
#include "VDK_Utils/Vektor.h"
#include "VDK_Debug/DebugMain.h"



void PlayerMovement::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{

}

void PlayerMovement::onEnable()
{
    moveActionIt = vdk_input::InputManager::getInstance()
        ->getAction("Move")
        ->suscribe(std::bind(&PlayerMovement::move, this, std::placeholders::_1));
    jumpActionIt = vdk_input::InputManager::getInstance()
        ->getAction("Jump")
        ->suscribe(std::bind(&PlayerMovement::jump, this, std::placeholders::_1));

    delete _direction;  //por si quedaba algo de la última vez que se hizo onEnable
    _direction = new vdk_Utils::Vektor3(0,0,0);
}

void PlayerMovement::onDisable()
{
    vdk_input::InputManager::getInstance()->getAction("Move")->unsuscribe(moveActionIt);
}

void PlayerMovement::awake()
{
    _transform = getGameObject()->getComponent<vdk_EC::Transform>();
}

void PlayerMovement::update()
{
    vdk_Utils::Vektor3 nextPos = _transform->getAbsolutePosition() + ((*_direction) * _movementSpeed);
    _transform->setAbsolutePosition(nextPos);

    
}

void PlayerMovement::onDestroy()
{
    delete _direction;
    vdk_debug::log("PlayerMovement destroyed\n");
}

void PlayerMovement::move(const vdk_input::Action::ActionContext &context)
{
    _direction->setX(std::get<vdk_input::Action::StickStatus>(context.stick).x);
    _direction->setZ(-std::get<vdk_input::Action::StickStatus>(context.stick).y);
}

void PlayerMovement::jump(const vdk_input::Action::ActionContext &context)
{

}