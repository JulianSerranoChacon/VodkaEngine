#include "PlayerMovement.h"

#include <iostream>

#include "VDK_Input/InputManager.h"
#include "VDK_EC/Transform.h"
#include "VDK_BasicComponents/Rigidbody.h"
#include "VDK_Utils/Vektor.h"
#include "VDK_Debug/DebugMain.h"
#include "VDK_EC/Transform.h"
#include "VDK_Input/InputManager.h"
#include "VDK_Utils/Vektor.h"
#include "VDK_BasicComponents/BasicComponentsDefs.h"
#include "VDK_BasicComponents/Collider.h"

void PlayerMovement::initSerializedFields(
    std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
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
    bindInputActionToFunc("Move", &PlayerMovement::move, this);
    bindInputActionToFunc("Jump", &PlayerMovement::jump, this);
    _direction = vdk_Utils::Vektor3();
}

void PlayerMovement::onDisable()
{
    unbindInputActionToFunc("Move", &PlayerMovement::move, this);
    unbindInputActionToFunc("Jump", &PlayerMovement::jump, this);
}

void PlayerMovement::awake()
{
    _transform = getGameObject()->getComponent<vdk_EC::Transform>();
    _rigidBody = getGameObject()->getComponent<vdk_physics::RigidBody>();

    if (_rigidBody != nullptr) {


        _rigidBody->freezeRotation(true, vdk_physics::PhysicAxes::X);
        _rigidBody->freezeRotation(true, vdk_physics::PhysicAxes::Y);
        _rigidBody->freezeRotation(true, vdk_physics::PhysicAxes::Z);

    }
    _grounded = false;
}

void PlayerMovement::update()
{
    _direction = ((_transform->forward() * _yInput) + (_transform->right() * _xInput));
    vdk_Utils::Vektor3 newVel = (_direction * _movementSpeed);
    newVel.setY(_rigidBody->getVelocity().getY());

    _rigidBody->setVelocity(newVel);
}

void PlayerMovement::onDestroy()
{
    vdk_debug::log(vdk_debug::getLoc(), "PlayerMovement destroyed\n");
}

void PlayerMovement::onCollisionEnter(const vdk_physics::Collision* collision) 
{
    //if (collision->other->getComponent<vdk_physics::Collider>().)
    int a = 0;
    vdk_debug::log(vdk_debug::getLoc(), "PRUEBA");
}

void PlayerMovement::onCollisionExit(const vdk_physics::Collision* collision) 
{

}


void PlayerMovement::move(const vdk_input::Action::ActionContext &context)
{
    _xInput = std::get<vdk_input::Action::StickStatus>(context.stick).x;
    _yInput = std::get<vdk_input::Action::StickStatus>(context.stick).y;
}

void PlayerMovement::jump(const vdk_input::Action::ActionContext &context)
{
    vdk_Utils::Vektor3 newVel = (_direction * _movementSpeed);
    newVel.setY(_jumpStrength);

    _rigidBody->setVelocity(newVel);
}

