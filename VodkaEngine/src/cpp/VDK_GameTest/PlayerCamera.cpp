#include "PlayerCamera.h"
#include "VDK_Input/InputManager.h"
#include "VDK_Debug/DebugMain.h"

#include <iostream>

void PlayerCamera::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{


}

void PlayerCamera::onEnable()
{
    bindInputActionToFunc("Look", &PlayerCamera::look, this);
    
}

void PlayerCamera::onDisable()
{
    unbindInputActionToFunc("Look", &PlayerCamera::look, this);
}

void PlayerCamera::awake()
{

}

void PlayerCamera::update()
{

}

void PlayerCamera::look(const vdk_input::Action::ActionContext &context)
{
    std::cout << context.mouse.x << "\n";
    //std::cout << std::get<vdk_input::Action::StickStatus>(context.stick).y << "\n";
}
