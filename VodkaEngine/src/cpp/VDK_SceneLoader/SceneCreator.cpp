#include "SceneCreator.h"
#include "SerializerLua.h"
#include "VDK_Debug/DebugMain.h"
#include "VDK_EC/Component.h"
#include "VDK_EC/ComponentFactory.h"
#include "VDK_EC/GameObject.h"
#include "VDK_EC/Scene.h"

#include "VDK_Utils/checkML.h"
#include "VDK_Utils/VdkException.h"

vdk_scene_loader::SceneCreator::SceneCreator(const char* sceneRoute, const char * script) : 
	_routeScene(sceneRoute),_routeScript(script) {



}

vdk_EC::Scene *vdk_scene_loader::SceneCreator::createScene()
{
    // a futuro si se crean mas deserializadores se hara una distincion para la obtencion de la
    // informacion
    try {

        _currentScene = new vdk_EC::Scene();
        
        SerializerLua deserializer;
        
        _deserializedData = deserializer.loadScene(_routeScene,_routeScript);
        
        objectsAndComponentsCreation();
        
        return _currentScene;
    }
    catch (vdk_Utils::VdkException& e) {
        delete _currentScene;
        throw;
    }
}

void vdk_scene_loader::SceneCreator::initializeScene()
{
    try
    {
        componetsInitialitation();
    }
    catch (vdk_Utils::VdkException& e)
    {
        throw;
    }
}

vdk_scene_loader::SceneCreator::~SceneCreator()
{

	//Se asume que la escena se encarga de borrar cada uno de los componentes evitando los memory leaks.
	_infoObjectsMap.clear();
    delete _deserializedData;
}

void vdk_scene_loader::SceneCreator::objectsAndComponentsCreation()
{

    // Primero se recorre los datos deserializados

    for(GameObjectData& GOD : _deserializedData->gameObjects)
    {
        // Se van a�adiendo los gameObjects vacios a la escena
        vdk_EC::GameObject *auxGO = _currentScene->addGameObject();

        _currentScene->setGameObjectId(auxGO, GOD.id);

        _currentScene->setActiveWithoutOnEnableOnDisable(auxGO, GOD.isActive);

        for(ComponentData& CD : GOD.components)
        {
            try
            {
                vdk_EC::Component *auxComp = _currentScene->addComponent(CD.className, auxGO, false);

                _currentScene->setComponentId(auxComp, CD.id);

                _currentScene->setEnableWithoutOnEnableOnDisable(auxComp, CD.isEnable);

                // Formato que se sigue para guardar la informacion de los componentes en el
                // unordered_map
                std::pair<vdk_EC::uid_t,
                      std::pair<std::unordered_map<std::string, vdk_EC::SerializedObject>,
                                vdk_EC::Component *>>
                    ComponentData = {
                        unsigned(CD.id),
                        {CD.initVariables, auxComp}
                    };

                _infoObjectsMap.insert(ComponentData);
            } catch (vdk_Utils::VdkException& e)
            {
                throw;
            } 
        }
    }

    // TODO Creacion de los prefabs junto a sus componentes
    vdk_debug::log("Creacion sin problemas");
}

void vdk_scene_loader::SceneCreator::componetsInitialitation()
{
    try
    {
        for(auto& info : _infoObjectsMap)
        {

            _currentScene->initComponent(info.second.first, info.second.second);
        }

        //TODO: despues de haber llamado al init, reasignar UIDs para que no haya repeticiones


        vdk_debug::log("inicializacion sin problemas");
    }
    catch (vdk_Utils::VdkException& e)
    {
        delete _currentScene;
        throw;
    }
}
