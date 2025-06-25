#include "SceneCreator.h"

#include "SerializerLua.h"
#include "VDK_Debug/DebugMain.h"
#include "VDK_EC/ComponentFactory.h"
#include "VDK_EC/Scene.h"

#include "VDK_Utils/checkML.h"
#include "VDK_Utils/VdkException.h"

vdk_scene_loader::SceneCreator::SceneCreator(const char* sceneRoute) : 
	_routeScene(sceneRoute) {



}

vdk_EC::Scene *vdk_scene_loader::SceneCreator::createScene()
{
    // a futuro si se crean mas deserializadores se hara una distincion para la obtencion de la
    // informacion
    try {

        _currentScene = new vdk_EC::Scene();
        
        SerializerLua deserializer;
        
        _deserializedData = deserializer.loadScene(_routeScene);
        
        objectsAndComponentsCreation();
        
        return _currentScene;
    }
    catch (vdk_Utils::VdkException e) {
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
    catch (vdk_Utils::VdkException e)
    {
        throw;
    }
}

void vdk_scene_loader::SceneCreator::setUIDs()
{
    
    try
    {
        //antes de reasignar los UIDs quitamos todos los GameObject de la lista de la escena,
        //para que no haya colisiones de UIDs
        _currentScene->clearGameObjectsList();

        _currentScene->clearComponentsLists();


        //reasignar el UID de los gameObjects
        for (auto& e : _gameObjectsMap) {

            auto& gameObject = e.second;

            _currentScene->reasingGameObjectId(gameObject);
        }



        //reasignar los UIDs de los componentes 
        for(auto& info : _initInfoComponentsMap){
            
            auto& comp = info.second.second;
            
            _currentScene->reasingComponentId(comp);
        }

      

        vdk_debug::log(vdk_debug::getLoc(), "Asignacion de UIDs terminada");
    }
    catch (vdk_Utils::VdkException e)
    {
        delete _currentScene;
        throw;
    }
    
}

vdk_scene_loader::SceneCreator::~SceneCreator()
{

	//Se asume que la escena se encarga de borrar cada uno de los componentes evitando los memory leaks.
	_initInfoComponentsMap.clear();
    _gameObjectsMap.clear();
    delete _deserializedData;
}

void vdk_scene_loader::SceneCreator::objectsAndComponentsCreation()
{
    //reccoremos todos los datos de los GameObject 

    for(GameObjectData& gameObjData : _deserializedData->gameObjects)
    {
        // Se van agregando los gameObjects vacios a la escena

        vdk_EC::GameObject *auxGO = _currentScene->addGameObject();

        //settear el ID al que hemos leido en la escena
        _currentScene->setGameObjectId(auxGO, gameObjData.id);

        //settear el nombre del GameObject
        _currentScene->setGameObjectName(auxGO, gameObjData.name);

        //settear el estado de activacion del objeto
        _currentScene->setActiveWithoutOnEnableOnDisable(auxGO, gameObjData.isActive);


        //reccoremos todos los datos de los Componentes

        for(ComponentData& compData : gameObjData.components)
        {
            try
            {  
                //agregar el componente a la escena
                //false porque no llamamos a ningun metodo de inicializacion
                vdk_EC::Component *auxComp = _currentScene->addComponent(compData.className, auxGO, false); 

                //solo si el componente existe, es decir si addComponent ha funcionado
                if (auxComp != nullptr) {
                    //settear el ID al que hemos leido en la escena
                    _currentScene->setComponentId(auxComp, compData.id);

                    //settear el estado de activacion del componente
                    _currentScene->setEnableWithoutOnEnableOnDisable(auxComp, compData.isEnable);


                    //insertamos el componente con su initData en el map, para luego recorrerlos mas facilmente
                    auto result = _initInfoComponentsMap.insert( { (unsigned int)compData.id, {compData.initVariables, auxComp}});
                    
                    if (!result.second) {

                        throw vdk_Utils::FatalVdkError("Error al settear el id de un Component, ya existia un Component con el mismo id");
                    }
                    
                }

            } catch (vdk_Utils::VdkException e)
            {
                throw;
            } 
        }

        //insertar el gameObject en la lista de gameObjects
        _gameObjectsMap.insert({ (unsigned int)gameObjData.id,auxGO});

    }

    vdk_debug::log(vdk_debug::getLoc(), "Creacion sin problemas");
}

void vdk_scene_loader::SceneCreator::componetsInitialitation()
{
    try
    {
        for(auto& info : _initInfoComponentsMap)
        {
            auto& initMap = info.second.first;

            auto& compPtr = info.second.second;

            //llamar al initSerializedFields de cada componente
            _currentScene->initComponent(initMap,compPtr);
        }

        vdk_debug::log(vdk_debug::getLoc(), "inicializacion sin problemas");
    }
    catch (vdk_Utils::VdkException e)
    {
        //IMPORTANTE: no hacemos delete, asumimos que la escena ya esta en alguna lista y que freeScenes se encargara de borrarla
        //delete _currentScene;
        
        throw;
    }
}
