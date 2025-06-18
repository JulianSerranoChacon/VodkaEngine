#include "ChangeSceneTest.h"

#include <VDK_Debug/DebugMain.h>
#include <VDK_Core/SceneManager.h>

#include <VDK_EC/Transform.h>   

#include <VDK_EC/Scene.h>




using namespace vdk_EC;
using namespace vdk_debug;


void ChangeSceneTest::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map)
{
	vdk_debug::log(vdk_debug::getLoc(), "Created changeSceneTest");

    GameObject* gameObj = getGameObject();

    const Scene* scene =  gameObj->getScene();

    myTr.setVDK_Object(getReference(map, "transformReference", scene));

    //myTrConst.setVDK_Object(getVDK_Object(map, "a"));

    GameObject* minion = dynamic_cast<GameObject*>(getReference(map, "GameObjectReference", scene));

    if (minion != nullptr) {

        //vdk_core::SceneManager::setPersistent(minion);
    }



    prefabGameObject.setVDK_Object(getPrefabReference(map, "prefabReference"));


    //addComponent<vdk_EC::Transform>();
    //removeComponent<vdk_EC::Transform>();
    



}

void ChangeSceneTest::awake()
{
    if (myTr != nullptr) {


        initialY = (myTr->getAbsolutePosition().getY());

        vdk_debug::log(vdk_debug::getLoc(), "{}", std::to_string(initialY));

    }

    if (prefabGameObject != nullptr) {
        
        auto tr = prefabGameObject->getComponent<Transform>();

        if (tr != nullptr) {
            vdk_debug::log(vdk_debug::getLoc(), "{}", std::to_string(tr->getAbsolutePosition().getY()));


           //GameObject* copy = instantiate(prefabGameObject);
        
           //auto copyTr = copy->getComponent<Transform>();

           //copyTr->setAbsolutePosition(vdk_Utils::Vektor3(-1, -1, -1));

           vdk_debug::log(vdk_debug::getLoc(), "{}", std::to_string(tr->getAbsolutePosition().getY()));

        }


    }

}

void ChangeSceneTest::update()
{
    if (changedScene) {
        //vdk_debug::log("Objeto sobrevive al cambio de escena");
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

        vdk_debug::log(vdk_debug::getLoc(), "C pulsado");

        vdk_core::SceneManager::getInstance()->desactiveScene("SamuTest.lua");
        vdk_core::SceneManager::getInstance()->activeScene("AdrianTest.lua");


        vdk_core::SceneManager::getInstance()->changeGameObjectScene(getGameObject());
        changedScene = true;

    }

}


