#pragma once

#ifndef	PLAYER_CAMERA_H
#define PLAYER_CAMERA_H

#include "VDK_EC/Component.h"
#include "VDK_Input/Action.h"

/*
 * @brief Movimiento de camara en primera persona con el raton.
 */
class PlayerCamera : public vdk_EC::Component
{
public:
	void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map) override;

    void onEnable() override;

    void onDisable() override;

    void awake() override;

    void update() override;

    void look(const vdk_input::Action::ActionContext &context);

private:


    
    vdk_input::Action::ActionCallList::iterator lookActionIt;
};



#endif