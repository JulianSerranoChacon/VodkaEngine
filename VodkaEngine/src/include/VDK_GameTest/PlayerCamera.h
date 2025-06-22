#pragma once

#ifndef	PLAYER_CAMERA_H
#define PLAYER_CAMERA_H

#include "VDK_EC/Component.h"
#include "VDK_Input/Action.h"

namespace vdk_EC
{
class Transform;
}


/*
 * @brief Movimiento de camara en primera persona con el raton estilo Doom.
   Ejemplo:
    {
        className = "class PlayerCamera",
        isEnable = true,
        id = 3,
        initializationVariables = {
            { name = "sensitivityX", value = 0.3, type0="float"}
        }
    }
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

    void esc(const vdk_input::Action::ActionContext &context);
private:
    vdk_EC::Transform *_transform = nullptr;

    float _sensitivityX = 0.0f;

    vdk_input::Action::ActionCallList::iterator lookActionIt;
    vdk_input::Action::ActionCallList::iterator escActionIt;

    bool locked = true;
};



#endif