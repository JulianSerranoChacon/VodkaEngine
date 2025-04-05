#include "PlayerMovement.h"

#include <iostream>

#include "VDK_Debug/DebugMain.h"
#include "VDK_EC/Transform.h"
#include "VDK_Input/InputManager.h"
#include "VDK_Utils/Vektor.h"

void PlayerMovement::initSerializedFields(
    std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{
}

void PlayerMovement::onEnable()
{

    bindInputActionToFunc("Move", &PlayerMovement::move, this);

    _direction = new vdk_Utils::Vektor3(0, 0, 0);
}

void PlayerMovement::onDisable()
{
    unbindInputActionToFunc("Move", &PlayerMovement::move, this);
}

void PlayerMovement::awake()
{
    _transform = getGameObject()->getComponent<vdk_EC::Transform>();
}

void PlayerMovement::update()
{
    _transform->setAbsolutePosition(_transform->getAbsolutePosition() +
                                    ((*_direction) * _movementSpeed));
}

void PlayerMovement::move(const vdk_input::Action::ActionContext &context)
{
    // std::cout << "X: " << std::get<vdk_input::Action::StickStatus>(context.stick).x << " Y: ";
    // std::cout << std::get<vdk_input::Action::StickStatus>(context.stick).y << "\n";

    _direction->setX(-std::get<vdk_input::Action::StickStatus>(context.stick).x);
    _direction->setZ(-std::get<vdk_input::Action::StickStatus>(context.stick).y);
}

void PlayerMovement::jump(const vdk_input::Action::ActionContext &context)
{
}