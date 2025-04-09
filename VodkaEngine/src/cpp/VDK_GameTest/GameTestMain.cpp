#pragma once
#include "GameTestMain.h"


#include <iostream>

#include <VDK_EC/ComponentFactory.h>

#include "TestComponent.h"
#include "PlayerMovement.h"
#include "PlayerCamera.h"
#include "ChangeSceneTest.h"

void registerComponents(){
    vdk_EC::ComponentFactory::getInstance()->registerComponent<TestComponent>();
    vdk_EC::ComponentFactory::getInstance()->registerComponent<PlayerMovement>();
    vdk_EC::ComponentFactory::getInstance()->registerComponent<PlayerCamera>();
    vdk_EC::ComponentFactory::getInstance()->registerComponent<ChangeSceneTest>();

}