#include "PlayerCamera.h"
#include "VDK_Input/InputManager.h"
#include "VDK_Debug/DebugMain.h"

#include <iostream>

void PlayerCamera::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{


}

void PlayerCamera::onEnable()
{
    
    lookActionIt = vdk_input::InputManager::getInstance()
        ->getAction("Look")
        ->suscribe(std::bind(&PlayerCamera::look, this, std::placeholders::_1));
    
}

void PlayerCamera::onDisable()
{
    vdk_input::InputManager::getInstance()->getAction("Look")->unsuscribe(lookActionIt);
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
