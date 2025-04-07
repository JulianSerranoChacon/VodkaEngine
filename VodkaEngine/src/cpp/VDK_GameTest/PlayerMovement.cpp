#include "PlayerMovement.h"

#include <iostream>

#include "VDK_Input/InputManager.h"
#include "VDK_EC/Transform.h"
#include "VDK_BasicComponents/Rigidbody.h"
#include "VDK_Utils/Vektor.h"
#include "VDK_Debug/DebugMain.h"



void PlayerMovement::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{
    auto iterator = map.find("movementSpeed");
    if(iterator != map.end())
        _movementSpeed = (iterator->second.getCastedBasicValue<float>()) / 10;
    else
        throw new std::runtime_error("Error creando PlayerMovement, no hay valor de movementSpeed");

    iterator = map.find("jumpStrength");
    if(iterator != map.end())
        _jumpStrength = (iterator->second.getCastedBasicValue<float>());
    else
        throw new std::runtime_error("Error creando PlayerCamera, no hay valor de jumpStrength");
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
    vdk_input::InputManager::getInstance()->getAction("Jump")->unsuscribe(jumpActionIt);
}

void PlayerMovement::awake()
{
    _transform = getGameObject()->getComponent<vdk_EC::Transform>();
    _rigidBody = getGameObject()->getComponent<vdk_physics::RigidBody>();

    _rigidBody->freezeRotation(true, vdk_physics::PhysicAxes::X);
    _rigidBody->freezeRotation(true, vdk_physics::PhysicAxes::Y);
    _rigidBody->freezeRotation(true, vdk_physics::PhysicAxes::Z);
}

void PlayerMovement::update()
{
    _rigidBody->setVelocity((*_direction) * _movementSpeed);
}

void PlayerMovement::onDestroy()
{
    delete _direction;
    vdk_debug::log("PlayerMovement destroyed\n");
}

void PlayerMovement::move(const vdk_input::Action::ActionContext &context)
{
    float xInput = std::get<vdk_input::Action::StickStatus>(context.stick).x;
    float yInput = std::get<vdk_input::Action::StickStatus>(context.stick).y;

    *_direction = ((_transform->forward() * yInput) + (_transform->right() * xInput));
}

void PlayerMovement::jump(const vdk_input::Action::ActionContext &context)
{

}