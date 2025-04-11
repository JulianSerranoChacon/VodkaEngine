#include "ChangeSceneTest.h"

#include <VDK_Debug/DebugMain.h>
#include <VDK_Core/SceneManager.h>


void ChangeSceneTest::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map)
{
	vdk_debug::log("Created changeSceneTest");
}

void ChangeSceneTest::update()
{
    if (changedScene) {
        vdk_debug::log("aaaaaaaa");

    }
}

void ChangeSceneTest::onEnable()
{
    bindInputActionToFunc("ChangeScene", &ChangeSceneTest::changeScene, this);
}

void ChangeSceneTest::onDisable()
{
    unbindInputActionToFunc("ChangeScene", &ChangeSceneTest::changeScene, this);
}

void ChangeSceneTest::changeScene(const vdk_input::Action::ActionContext& context)
{
    if (std::get<bool>(context.pressed)) {

        vdk_debug::log("C pulsado");

        vdk_main::SceneManager::desactiveScene("ChangeScene1.lua");
        vdk_main::SceneManager::activeScene("ChangeScene2.lua");


        vdk_main::SceneManager::changeGameObjectScene(getGameObject());
        changedScene = true;

    }

}
