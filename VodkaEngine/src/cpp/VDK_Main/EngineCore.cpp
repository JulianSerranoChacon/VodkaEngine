#include "EngineCore.h"

#include "VDK_BasicComponents/BasicComponentsMain.h"

#include "VDK_SceneLoader/SceneCreator.h"

#include <chrono>

#include <VDK_Utils/VDK_Time.h>

#include "VDK_Debug/DebugMain.h"
#include "VDK_Sound/SoundManager.h"


#include "VDK_Utils/VdkException.h"

#include "SceneManager.h"

#include "VDK_EC/Scene.h"


using namespace vdk_scene_loader;
using namespace vdk_debug;
using namespace vdk_input;
using namespace vdk_render;
using namespace vdk_sound;
using namespace vdk_EC;
using namespace vdk_basic_components;

using std::string;


namespace vdk_main
{


#pragma region Metodos publicos

void EngineCore::initEngine()
{
    initModules();
    initComponentFactory();
    registerEngineComponents();
    loadConfig();
}

void EngineCore::loadGame()
{
    loadDll();
    loadFirstScene();
}

void EngineCore::runEngine()
{
    runMainLoop();
}

void EngineCore::freeGame()
{
    freeScenes();
    freeComponentFactory();
    freeDll();
}

void EngineCore::freeEngine()
{
    freeModules();
    //freeDll();
}

#pragma endregion

#pragma region Metodos de inicializacion

void EngineCore::initModules()
{
    // INIT RENDER
    if(RenderManager::getInstance() == nullptr)
    {
        RenderManager::init(); // lo inicializamos (se inicializa en la cnstructora
                                           // claro)
    }
    _renderManager = RenderManager::getInstance();

    auto window = RenderManager::getInstance()->getWindow();

    // INIT INPUT
    InputManager::init(window);
    InputManager::getInstance()->generateDefaultActionMap();

    // INIT SOUND
    SoundManager::init();

    
    //inicializar el sceneManager
    SceneManager::setEngineCore(this);

}

void EngineCore::initComponentFactory()
{
    // creacion del singleton de ComponentFactory
    ComponentFactory::init();
}

void EngineCore::registerEngineComponents()
{
    vdk_basic_components::registerEngineComponents();
}

void EngineCore::loadConfig()
{
    std::ifstream file(CONFIG_FILE);

    if(!file)
    {
        std::cerr << "No se pudo abrir el archivo de configuracion." << std::endl;
    }

    std::string line;

    while(std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string key, value;

        if(std::getline(iss, key, ':') && std::getline(iss >> std::ws, value))
        {
            _configData[key] = value;
        }
    }

    file.close();

    // Acceder a los valores leidos
    log("gameDllName: " + _configData["gameDllName"] + "\nfirstSceneName: " +
                   _configData["firstSceneName"] + "\nscenesPath: " + _configData["scenesPath"] +
                   "\nprefabsPath: " + _configData["prefabsPath"]);
}

void EngineCore::loadDll()
{
    _hModule = LoadLibraryA(_configData["gameDllName"].c_str());

    if(!_hModule)
    {
        error("Error al cargar la dll del juego con nombre: " +
                         _configData["gameDllName"] + " CodigoError: "+std::to_string(GetLastError()));
        return;
    }

    auto miFuncion = reinterpret_cast<void (*)()>(GetProcAddress(_hModule, "registerComponents"));

    if(!miFuncion)
    {
        error("Error al obtener la funcion. Codigo: " + std::to_string(GetLastError()));
        FreeLibrary(_hModule);
        return;
    }
    miFuncion();
}

void EngineCore::loadFirstScene()
{
    //creamos la escena _persistentScene
    _persistentScene = new Scene();


    //TODO: parametros en el fichero .cfg para decicdir si mantener cargada la primera escena
    activeScene(_configData["firstSceneName"]);


}

#pragma endregion


void EngineCore::runMainLoop()
{
    // para medir el tiempo
    std::chrono::time_point<std::chrono::high_resolution_clock> lastTime;
    std::chrono::time_point<std::chrono::high_resolution_clock> currTime;

    // obtener el tiempoActual
    currTime = std::chrono::high_resolution_clock::now();

    double fixedUpdateDelay = 0;

    _running = true;

    // bucle principal
    while(_running && !vdk_input::InputManager::getInstance()->getQuit())
    {

        lastTime = currTime;
        currTime = std::chrono::high_resolution_clock::now();

        // calcular el delta time
        // esto te lo da en milisegundos
        //_deltaTime = (std::chrono::duration_cast<std::chrono::milliseconds>(currTime - lastTime)).count(); 
        //esto en segundos (lo q usa ogre)
        _deltaTime = (std::chrono::duration<float>(currTime - lastTime)).count();

        vdk_Utils::Time::setDeltaTime(_deltaTime);

        fixedUpdateDelay += _deltaTime;

        uint8_t fixedUpdateCount = 0;

        // ejecutar los fixedUpdate que esten atrasados
        while(fixedUpdateDelay >= FIXED_DELTA_TIME)
        {

            fixedUpdateDelay -= FIXED_DELTA_TIME;
            fixedUpdateCount++;

            fixedUpdate();

            // si hemos llegado al maximo de fixed update por frame
            if(fixedUpdateCount > MAX_FIXED_UPDATE_PER_FRAME)
            {
                // salir del bucle
                fixedUpdateDelay = 0;
            }
        }

        handleEvents();
        vdk_sound::SoundManager::getInstance()->update();

        update();
        lateUpdate();
        render();

        // agrega/quita objetos, actualiza las listas de las escenas, carga/descarga escenas ...
        refresh();
    }

}


#pragma region Metodos de cierre

void EngineCore::freeComponentFactory()
{
    // borrar el singleton de ComponentFactory
    // IMPORTANTE: debe hacerse antes de liberar la dll
    vdk_EC::ComponentFactory::close();
}

void EngineCore::freeDll()
{
    // Liberar la DLL
    FreeLibrary(_hModule);
}

void EngineCore::freeModules()
{
    InputManager::close();

    RenderManager::close();

    SoundManager::close();
}

void EngineCore::freeScenes()
{
    //TODO: liberar escenas cargadas

    log("deleting loaded scenes...");
    for (auto& e : _loadedScenes) {

        log("deleting scene" + e.second->_name.value());
        delete e.second; // Libera el objeto en memoria
    }
    log("loaded scenes deleted\n");


    log("deleting active scenes...");
    for(auto &e : _activeScenes)
    {
        log("deleting scene" + e.second->_name.value());
        delete e.second; // Libera el objeto en memoria
    }
    _activeScenes.clear();
    log("active scenes deleted\n");
}


#pragma endregion


#pragma region Metodos de carga y descarga de escenas

void EngineCore::loadScene(const std::string& sceneName)
{
    //si la escena ya figura como cargada, no hacemos nada
    if (_loadedScenes.find(sceneName) != _loadedScenes.end()) {
        return;
    }

    //TODO: cambiar SceneCreator para que no necesite la ruta de prefabs
    //TODO: gestion de errores si no se encuentran las rutas de escenas o prefabs


    //obtener rutas de escenas y prefabs
    string sceneFile = _configData["scenesPath"] + sceneName;
    string prefabsFile = _configData["prefabsPath"] + _configData["prefabsFileName"];

    //crear un scene creator con las rutas
    SceneCreator* sceneCreator =  new SceneCreator(sceneFile.c_str(), prefabsFile.c_str());

    //creamos la escena
    Scene* scene = sceneCreator->createScene();
    scene->_name = sceneName;


    // TODO: agregar escena de fisicas


    //llamamos al initSerialized fields de los componentes
    sceneCreator->initializeScene();

    //borramos el scene creator
    delete sceneCreator;

    //agregamos la escena como cargada
    _loadedScenes.insert({ sceneName, scene });

}

void EngineCore::activeScene(const std::string& sceneName, bool useLoaded)
{
    //TODO: gestion de desactivar y activar en el mismo frame

    //si la escena ya estaba activa ,  no hacemos nada
    if (_activeScenes.find(sceneName) != _activeScenes.end()) {

        return;
    }

    auto it = _loadedScenes.find(sceneName);

    //si la escena ya estaba cargada
    if (it != _loadedScenes.end()) {

        //la nueva escena que va a ser activada
        Scene* newScene;

        //si se ha indicado que se use la escena cargada, usamos directamente la cargada
        if (useLoaded) {

            newScene = it->second;

            //la escena deja de figurar como cargada
            _loadedScenes.erase(it);
        }
        else { // si no,  se hace una copia de la escena cargada

            Scene* originalScene = it->second;

            //TODO: implementar constructor por copia de la escena para garantizar que funciona correctamente

            //llamamos al constructor por copia de la escena
            newScene = new Scene(*originalScene);
        }

        //en cualquier caso, inicializamos los componentes e insertamos la escena 

        //llamar al awake/start/onEnable de todos los componentes de la escena
        awakeComponentsInScene(newScene);
        startComponentsInScene(newScene);
        enableComponentsInScene(newScene);

        //agregamos la escena a la lista de escenas que tienen que ser activadas
        _toActiveScenes.insert({ newScene });

    }
    else { // si la escena no estaba cargada 

        //llamamos a loadScene para que cargue la escena en memoria
        loadScene(sceneName);

        //TODO: CUIDADO, esto puede causar recursion infinita si no se manejan bien los errores 

        //llamamos a este mismo metodo con useLoaded = true, para que active la escena
        activeScene(sceneName, true);
    }

}

void EngineCore::unloadScene(const std::string& sceneName)
{
    auto it = _loadedScenes.find(sceneName);

    //si la escena no estaba cargada, no hacemos nada
    if (it == _loadedScenes.end()) {
        return;
    }

    
    Scene* scene = it->second;

    //eliminar la escena como cargada
    _loadedScenes.erase(it);
    
    //TODO: asegurarse de que el destructor de la escena elimina correctamente las escenas cargadas, posible memory leak

    //liberar memoria de la escena
    delete scene;
}

void EngineCore::desactiveScene(const std::string& sceneName)
{
    //TODO: gestion de activar y descativar en el mismo frame

    auto it = _activeScenes.find(sceneName);

    //si la escena no esta activa, no hacemos nada
    if (it == _activeScenes.end()) {
        return;
    }

    //agregamos la escena a la lista de escenas a desactivar
    _toDesactiveScenes.insert({ it->second });
}



#pragma endregion


#pragma region cambio de objetos entre escenas


void EngineCore::changeGameObjectScene(vdk_EC::GameObject* gameObject, const std::string& newSceneName)
{
    //obtener el _uid del objeto, y el nombre de la escena a la que pertenece actualmente
    uid_t _uid = gameObject->getUID();
    std::optional<string> originalSceneName = gameObject->_scene->_name;

    auto it = _toChangeSceneObjects.find(_uid);

    //si no estaba en la lista de objetos a cambiar de escena
    if (it == _toChangeSceneObjects.end()) {

        //insertamos el elemento a la lista
        _toChangeSceneObjects.insert({_uid,{ originalSceneName,newSceneName}});

    }
    else { // si ya estaba en la lista de objetos a cambiar de escena

        //cambiamos el valor de newSceneName al nuevo asignado

        it->second.second = newSceneName;
    }

}

void EngineCore::setPersistent(vdk_EC::GameObject* gameObject)
{

}


#pragma endregion




#pragma region Metodos bucle principal


void EngineCore::handleEvents()
{
    // llamar al update del input manager
    vdk_input::InputManager::getInstance()->update();
}

void EngineCore::update()
{
    // llamar al update de todas las escenas
    for(auto &it : _activeScenes)
    {
        updateScene(it.second);
    }

    updateScene(_persistentScene);

}

void EngineCore::lateUpdate()
{
    // llamar al update de todas las escenas
    for(auto &it : _activeScenes)
    {
        lateUpdateScene(it.second);
    }

    lateUpdateScene(_persistentScene);
}

void EngineCore::fixedUpdate()
{
    // llamar al fixedUpdate de todas las escenas
    for(auto &it : _activeScenes)
    {
        fixedUpdateScene(it.second);
    }

    fixedUpdateScene(_persistentScene);


    // llamar al update de todos los componentes de PHYSICS
    for(auto &it : _activeScenes)
    {
        updatePhysicsComponentsInScene(it.second);
    }

    updatePhysicsComponentsInScene(_persistentScene);

    // TODO: llamar al tick del modulo de fisicas
}

void EngineCore::render()
{
    // llamar al render de todas las escenas
    for(auto &it : _activeScenes)
    {
        // llamar al update de todos los componentes RENDER
        renderScene(it.second);
    }

    renderScene(_persistentScene);

    // llamar al update de todos los componentes UI
    for(auto &it : _activeScenes)
    {
        // llamar al update de todos los componentes RENDER
        renderUIScene(it.second);
    }

    renderUIScene(_persistentScene);


    _renderManager->renderFrame();

    // TODO: Conexion UI-RENDER ?
}

void EngineCore::refresh()
{

    // agregar nuevos componentes
    for(auto &it : _activeScenes)
    {
        addComponentsInScene(it.second);
    }

    addComponentsInScene(_persistentScene);

    // eliminar componentes
    for(auto &it : _activeScenes)
    {
        deleteComponentsInScene(it.second);
    }

    deleteComponentsInScene(_persistentScene);

    // cambiar de listas los componentes
    for(auto &it : _activeScenes)
    {
        changeComponentsEnableStateInScene(it.second);
    }

    changeComponentsEnableStateInScene(_persistentScene);

    // No hace falta hacer flush/refresh en los GameObjects, ya que al no estar recorriendo su lista
    // se agregan y se quitan inmediatamente al llamar a un Destroy/Instantiate

    // gestion de cambios de escenas
    refreshScenes();
}

#pragma endregion


#pragma region Metodos de gestion de escenas

#pragma region Actualizacion de escenas



// llama al update de los componentes UPDATE
void EngineCore::updateScene(vdk_EC::Scene *scene)
{
    // obtener la lista de componentes activos de tipo UPDATE
    auto &enabledComponents =
        scene->_compTypeDataList[(int)vdk_EC::CompType::UPDATE].enabledComponents;

    // ejecutar el update de todos los componentes activos
    for(auto &it : enabledComponents)
    {
        it.second->update();
    }
}

// llama al lateUpdate de los componentes UPDATE
void EngineCore::lateUpdateScene(vdk_EC::Scene *scene)
{
    // obtener la lista de componentes activos de tipo UPDATE
    auto &enabledComponents =
        scene->_compTypeDataList[(int)vdk_EC::CompType::UPDATE].enabledComponents;

    // ejecutar el update de todos los componentes activos
    for(auto &it : enabledComponents)
    {
        it.second->lateUpdate();
    }
}

// llama al fixedUpdate de los componentes UPDATE
void EngineCore::fixedUpdateScene(vdk_EC::Scene *scene)
{
    // obtener la lista de componentes activos de tipo UPDATE
    auto &enabledComponents =
        scene->_compTypeDataList[(int)vdk_EC::CompType::UPDATE].enabledComponents;

    // ejecutar el fixedUpdate de todos los componentes activos
    for(auto &it : enabledComponents)
    {
        it.second->fixedUpdate();
    }
}

void EngineCore::updatePhysicsComponentsInScene(vdk_EC::Scene *scene)
{
    // obtener la lista de componentes activos de tipo PHYSICS
    auto &enabledComponents =
        scene->_compTypeDataList[(int)vdk_EC::CompType::PHYSICS].enabledComponents;

    // ejecutar el fixedUpdate de todos los componentes activos
    for(auto &it : enabledComponents)
    {
        it.second->update();
    }
}

// llama al tick de todos los componentes de RENDER
void EngineCore::renderScene(vdk_EC::Scene *scene)
{
    // obtener la lista de componentes activos de tipo RENDER
    auto &enabledComponents =
        scene->_compTypeDataList[(int)vdk_EC::CompType::RENDER].enabledComponents;

    // ejecutar el update de todos los componentes activos
    for(auto &it : enabledComponents)
    {
        it.second->update();
    }
}

// llama al tick de todos los componentes de UI
void EngineCore::renderUIScene(vdk_EC::Scene *scene)
{
    // obtener la lista de componentes activos de tipo UI
    auto &enabledComponents = scene->_compTypeDataList[(int)vdk_EC::CompType::UI].enabledComponents;

    // ejecutar el update de todos los componentes activos
    for(auto &it : enabledComponents)
    {
        it.second->update();
    }
}


#pragma endregion


#pragma region Refresh de escenas


// REFRESH

void EngineCore::addComponentsInScene(vdk_EC::Scene *scene)
{
    for(auto &it : scene->_compTypeDataList)
    {
        scene->addComponents(it.enabledComponents, it.disabledComponents, it.newComponents);
        it.newComponents.clear();
    }
}

void EngineCore::deleteComponentsInScene(vdk_EC::Scene *scene)
{
    for(auto &it : scene->_compTypeDataList)
    {
        scene->deleteComponents(it.enabledComponents, it.disabledComponents, it.toBeDeleted);
        it.toBeDeleted.clear();
    }
}

void EngineCore::changeComponentsEnableStateInScene(vdk_EC::Scene *scene)
{
    for(auto &it : scene->_compTypeDataList)
    {
        scene->changeEnableStateComponents(it.enabledComponents, it.disabledComponents,
                                           it.toChangeEnableState);
        it.toChangeEnableState.clear();
    }
}

void EngineCore::refreshScenes()
{
    //TODO: gestion de activar y desactivar en el mismo frame
 

    //eliminar escenas
    for (auto& e : _toDesactiveScenes) {
        
        //buscar la escena en la lista de escenas activas
        auto it = _activeScenes.find(e->_name.value());

        //si la encontramos (deberiamos encontrarla siempre)
        if (it != _activeScenes.end()) {
            
            Scene* scene = it->second;

            //la quitamos de la lista de escenas activas
            _activeScenes.erase(it);
            
            //borramos la escena
            delete scene;
        }
    }

    //agregar escenas al bucle de ejecucion
    for (auto& e : _toActiveScenes) {

        //agregar la escena a la lista de escenas activas
        _activeScenes.insert({ e->_name.value(),e});
    }


    //limpiar las listas 
    _toDesactiveScenes.clear();
    _toActiveScenes.clear();
}

#pragma endregion


#pragma region initialize componentes in scene

void EngineCore::awakeComponentsInScene(vdk_EC::Scene *scene)
{
    for(auto &list : scene->_compTypeDataList)
    {
        for(auto &c : list.newComponents)
        {
            c->awake();
        }
    }
}

void EngineCore::startComponentsInScene(vdk_EC::Scene *scene)
{
    for(auto &list : scene->_compTypeDataList)
    {
        for(auto &c : list.newComponents)
        {
            c->start();
        }
    }
}

void EngineCore::enableComponentsInScene(vdk_EC::Scene *scene)
{
    for(auto &list : scene->_compTypeDataList)
    {
        for(auto &c : list.newComponents)
        {
            //solo llamamos al on enable si corresponde
            if(c->isEnabled() && c->getGameObject()->isActive() &&
               c->getGameObject()->isActiveInHierarchy())
            {

                c->onEnable();
            }
        }
    }
}

#pragma endregion



#pragma endregion


} // namespace vdk_main