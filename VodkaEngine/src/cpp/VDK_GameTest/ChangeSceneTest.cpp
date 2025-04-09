#include "ChangeSceneTest.h"

#include <VDK_Debug/DebugMain.h>
#include <VDK_Main/SceneManager.h>


void ChangeSceneTest::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map)
{
	vdk_debug::log("Created changeSceneTest");
}

void ChangeSceneTest::update()
{
}

void ChangeSceneTest::onEnable()
{
    //changeSceneActionIt = vdk_input::InputManager::getInstance()
      //  ->getAction("changeScene")
       // ->suscribe(std::bind(&ChangeSceneTest::changeScene, this, std::placeholders::_1));
}

void ChangeSceneTest::onDisable()
{
    //vdk_input::InputManager::getInstance()->getAction("changeScene")->unsuscribe(changeSceneActionIt);
}

void ChangeSceneTest::changeScene(const vdk_input::Action::ActionContext& context)
{
    if (std::get<bool>(context.pressed)) {

        vdk_debug::log("C pulsado");

        //vdk_main::SceneManager::desactiveScene("ChangeScene1.lua");
        //vdk_main::SceneManager::activeScene("ChangeScene2.lua");

    }

}
