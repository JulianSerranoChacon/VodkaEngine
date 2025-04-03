#pragma once

#ifndef PLAYER_MOVEMENT_H
#define PLAYER_MOVEMENT_H

#include "VDK_EC/Scene.h"
#include "VDK_Input/Action.h"

namespace vdk_Utils
{
class Vektor3;
}

namespace vdk_EC
{
class Transform;
}



/*
* @brief Movimiento en primera persona con salto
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



    void move(const vdk_input::Action::ActionContext &context);
    void jump(const vdk_input::Action::ActionContext &context);
private:
    float _movementSpeed = 0.5;
    vdk_Utils::Vektor3 *_direction;
    vdk_EC::Transform *_transform;

    vdk_input::Action::ActionCallList::iterator moveActionIt;
    vdk_input::Action::ActionCallList::iterator jumpActionIt;
};


#endif