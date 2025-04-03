#include "PlayerMovement.h"

#include <iostream>

#include "VDK_Input/InputManager.h"
#include "VDK_EC/Transform.h"
#include "VDK_Utils/Vektor.h"



void PlayerMovement::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{

}

void PlayerMovement::onEnable()
{
    /*
    moveForwardActionIt =  vdk_input::InputManager::getInstance()
        ->getAction("MoveForward")
        ->suscribe(std::bind(&PlayerMovement::moveForward, this, std::placeholders::_1));
    moveBackwardsActionIt = vdk_input::InputManager::getInstance()
        ->getAction("MoveBackwards")
        ->suscribe(std::bind(&PlayerMovement::moveBackwards, this, std::placeholders::_1));
    moveLeftActionIt = vdk_input::InputManager::getInstance()
        ->getAction("MoveLeft")
        ->suscribe(std::bind(&PlayerMovement::moveLeft, this, std::placeholders::_1));
    moveRightActionIt = vdk_input::InputManager::getInstance()
        ->getAction("MoveRight")
        ->suscribe(std::bind(&PlayerMovement::moveRight, this, std::placeholders::_1));
    jumpActionIt = vdk_input::InputManager::getInstance()
        ->getAction("Jump")
        ->suscribe(std::bind(&PlayerMovement::jump, this, std::placeholders::_1));
    */

    _direction = new vdk_Utils::Vektor3(0,0,0);
}

void PlayerMovement::onDisable()
{
    /*
    vdk_input::InputManager::getInstance()->getAction("MoveForward")->unsuscribe(moveForwardActionIt);
    vdk_input::InputManager::getInstance()->getAction("MoveBackwards")->unsuscribe(moveBackwardsActionIt);
    vdk_input::InputManager::getInstance()->getAction("MoveLeft")->unsuscribe(moveLeftActionIt);
    vdk_input::InputManager::getInstance()->getAction("MoveRight")->unsuscribe(moveRightActionIt);
    vdk_input::InputManager::getInstance()->getAction("Jump")->unsuscribe(jumpActionIt);
    */
}

void PlayerMovement::awake()
{
    _transform = getGameObject()->getComponent<vdk_EC::Transform>();
}

void PlayerMovement::update()
{
    std::cout << (*_direction).getX() << "\n";
    _transform->setAbsolutePosition(_transform->getAbsolutePosition() +
                                    ((*_direction) * _movementSpeed));
    
}

void PlayerMovement::moveForward(const vdk_input::Action::ActionContext &context)
{
    if(std::get<bool>(context.pressed))
        _direction->setZ(-1);
    else 
        _direction->setZ(0);

}

void PlayerMovement::moveBackwards(const vdk_input::Action::ActionContext &context)
{
    if(std::get<bool>(context.pressed))
        _direction->setZ(1);
    else
        _direction->setZ(0);
}

void PlayerMovement::moveLeft(const vdk_input::Action::ActionContext &context)
{
}

void PlayerMovement::moveRight(const vdk_input::Action::ActionContext &context)
{
}

void PlayerMovement::jump(const vdk_input::Action::ActionContext &context)
{
}