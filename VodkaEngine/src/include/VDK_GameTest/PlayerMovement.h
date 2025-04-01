#pragma once

#ifndef PLAYER_MOVEMENT_H
#define PLAYER_MOVEMENT_H

#include "VDK_EC/Component.h"
#include "VDK_Input/Action.h"

/*
* @brief Movimiento en primera persona con salto, es necesario que el gameObject que
* esté suscrito tenga camara.
*/
class PlayerMovement : public vdk_EC::Component
{
public:
    void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map) override;

    void onEnable() override;

    void update() override;

    void getAction(const vdk_input::Action::ActionContext &context);


private:
};


#endif