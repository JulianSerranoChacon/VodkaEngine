#pragma once

#ifndef PLAYER_MOVEMENT_H
#define PLAYER_MOVEMENT_H

#include "VDK_EC/Scene.h"
#include "VDK_Input/Action.h"
#include "VDK_Utils/Vektor.h"

namespace vdk_Utils
{
class Vektor3;
}

namespace vdk_EC
{
class Transform;
}

namespace vdk_physics 
{
class RigidBody;
}



/*
* @brief Movimiento en primera persona con salto
* Ejemplo:
 {
    className = "class PlayerMovement",
    isEnable = true,
    id = 2,
    initializationVariables = {
        { name = "movementSpeed", value = 5, type0="float"},
        { name = "jumpStrength", value = 1, type0="float"}
    }
 }
*/
class PlayerMovement : public vdk_EC::Component
{
public:
    void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map) override;

    void onEnable() override;

    void onDisable() override;

    void awake() override;

    void update() override;

    void onDestroy() override;

    void onCollisionEnter(const vdk_physics::Collision* collision) override;
    void onCollisionExit(const vdk_physics::Collision* collision) override;


    void move(const vdk_input::Action::ActionContext &context);
    void jump(const vdk_input::Action::ActionContext &context);
private:
    float _movementSpeed = 0.0f;
    float _jumpStrength = 0.0f;
    bool _grounded = false;

    float _xInput = 0.0f;
    float _yInput = 0.0f;

    vdk_Utils::Vektor3 _direction;
    vdk_EC::Transform *_transform = nullptr;
    vdk_physics::RigidBody* _rigidBody = nullptr;

    vdk_input::Action::ActionCallList::iterator moveActionIt;
    vdk_input::Action::ActionCallList::iterator jumpActionIt;
};


#endif