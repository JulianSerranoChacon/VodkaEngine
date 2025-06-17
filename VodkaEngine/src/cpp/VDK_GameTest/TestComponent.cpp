#pragma once
#include "TestComponent.h"
#include <iostream>

#include "VDK_Input/InputManager.h"
#include "VDK_Debug/DebugMain.h"
#include "VDK_EC/GameObject.h"
#include "VDK_EC/Scene.h"
#include "VDK_Physics/PhysicsManager.h"


void TestComponent::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map)
{
    vdk_debug::log(vdk_debug::getLoc(), "Se llama a initSerializedFiedls");
}

void TestComponent::onEnable()
{
    bindInputActionToFunc("Raycast", &TestComponent::testRaycast, this);
    bindInputActionToFunc("Look", &TestComponent::getAction, this);
}

void TestComponent::onDisable()
{
    unbindInputActionToFunc("Raycast", &TestComponent::testRaycast, this);
    unbindInputActionToFunc("Look", &TestComponent::getAction, this);
}

void TestComponent::update()
{
	

}

void TestComponent::testRaycast(const vdk_input::Action::ActionContext& context)
{
    if(std::get<bool>(context.pressed))
    {
        vdk_physics::RaycastHitData* hit = new vdk_physics::RaycastHitData;
        if (vdk_physics::PhysicsManager::getInstance()->raycast(getGameObject()->getScene()->getName(), vdk_Utils::Vektor3(0, 10, 0), vdk_Utils::Vektor3(0, -5, 0), 100, hit))
        {
            vdk_debug::log(vdk_debug::getLoc(), "Hit at: {}", std::to_string(hit->distance));
        }
    }

}

void TestComponent::getAction(const vdk_input::Action::ActionContext& context)
{
    auto s = std::get<vdk_input::Action::StickStatus>(context.stick);

    vdk_debug::log(vdk_debug::getLoc(), "{} {}", std::to_string(s.x), std::to_string(s.y));
}
