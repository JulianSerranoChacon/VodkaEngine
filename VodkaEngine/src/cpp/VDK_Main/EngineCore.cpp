#include "EngineCore.h"

#include "VDK_BasicComponents/BasicComponentsMain.h"

#include "VDK_SceneLoader/SceneCreator.h"

#include <chrono>

#include "VDK_BasicComponents/Collider.h"
#include "VDK_Physics/PhysicDefs.h"
#include "VDK_Physics/PhysicsManager.h"
#include "VDK_Time.h"
#include <VDK_Utils/VDK_Time.h>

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
    freeComponentFactory();
    freeDll();
    freeScenes();
}

void EngineCore::freeEngine()
{
    freeModules();
}

#pragma endregion

void EngineCore::initModules()
{
    //INIT RENDER

    if(vdk_render::RenderManager::getInstance() == nullptr)
    vdk_render::RenderManager::init();   //lo inicializamos (se inicializa en la cnstructora claro)
 
    vdk_render::RenderManager::getInstance()->setUpMockScene();    //esto ya casi no hace nada
    //vdk_render::helloRender();    //esto es solo un cout

    vdk_physics::PhysicsManager::init();

    auto window = vdk_render::RenderManager::getInstance()->getWindow();

    // INIT INPUT
    //_input.init(window);
    vdk_input::InputManager::init(window);
    vdk_input::InputManager::getInstance()->generateDefaultActionMap();
}

void EngineCore::initComponentFactory()
{
    // creacion del singleton de ComponentFactory
    //_componentFactory = new vdk_EC::ComponentFactory();
    vdk_EC::ComponentFactory::init();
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
    std::cout << "gameDllName: " << _configData["gameDllName"] << std::endl;
    std::cout << "firstSceneName: " << _configData["firstSceneName"] << std::endl;
    std::cout << "scenesPath: " << _configData["scenesPath"] << std::endl;
}

void EngineCore::loadDll()
{
    _hModule = LoadLibraryA(_configData["gameDllName"].c_str());

    if(!_hModule)
    {
        std::cerr << "Error al cargar la dll del juego con nombre: " << _configData["gameDllName"]
                  << " CodigoError: " << GetLastError() << std::endl;

        return;
    }

    auto miFuncion = reinterpret_cast<void (*)()>(GetProcAddress(_hModule, "registerComponents"));

    if(!miFuncion)
    {
        std::cerr << "Error al obtener la funcion. Codigo: " << GetLastError() << std::endl;
        FreeLibrary(_hModule);
        return;
    }
    miFuncion();
}

void EngineCore::loadFirstScene()
{
    loadScene(_configData["firstSceneName"]);
}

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
    //while(_running && !_input.getQuit())
    
    while(_running && !vdk_input::InputManager::getInstance()->getQuit())
    {

        lastTime = currTime;
        currTime = std::chrono::high_resolution_clock::now();

        // calcular el delta time
        _deltaTime =
            (std::chrono::duration_cast<std::chrono::milliseconds>(currTime - lastTime)).count();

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

        update();
        lateUpdate();
        render();

        // agrega/quita objetos, actualiza las listas de las escenas, carga/descarga escenas ...
        refresh();
    }
}

void EngineCore::freeComponentFactory()
{
    //borrar el singleton de ComponentFactory
    //IMPORTANTE: debe hacerse antes de liberar la dll
    vdk_EC::ComponentFactory::close();
    //delete _componentFactory;
}

void EngineCore::freeDll()
{
    // Liberar la DLL
    FreeLibrary(_hModule);
}

void EngineCore::freeModules()
{
    // free physics
    vdk_physics::PhysicsManager::close();

    // free input
    vdk_input::InputManager::close();

    // free render
    vdk_render::RenderManager::close();

    // free input
    //_input.free();
    
    // free render
    //vdk_render::RenderManager::getInstance()->free();
}

void EngineCore::loadScene(std::string sceneName)
{
    _toLoadScenes.push_back(sceneName);

    vdk_EC::Scene *scene = new vdk_EC::Scene();
    scene->_name = sceneName;

    vdk_physics::PhysicsManager::getInstance()->createPhysicScene(scene->_name);

    _scenes.insert({sceneName, scene});

    std::string sceneFile = _configData["scenesPath"] + sceneName;

    vdk_scene_loader::SceneCreator sceneCreator(sceneFile.c_str(), scene);
}

void EngineCore::freeScenes()
{
    std::cout << "deleting scenes..\n";
    for(auto &pair : _scenes)
    {
        std::cout << "deleting scene" << pair.second->_name << "\n";
        delete pair.second; // Libera el objeto en memoria
    }
    _scenes.clear();
    std::cout << "scenes deleted\n";
}

#pragma region Metodos bucle principal

void EngineCore::handleEvents()
{
    // llamar al update del input manager
    vdk_input::InputManager::getInstance()->update();
}

void EngineCore::update()
{
    // llamar al update de todas las escenas
    for(auto &it : _scenes)
    {
        vdk_input::InputManager::getInstance()->update();
        updateScene(it.second);
    }
}

void EngineCore::lateUpdate()
{
    // llamar al update de todas las escenas
    for(auto &it : _scenes)
    {
        lateUpdateScene(it.second);
    }
}

void EngineCore::fixedUpdate()
{

    // TODO actualizar posiciones de rigidbodies

    // TODO simular la fisica

    // TODO actualizar posiciones de los transforms

    // TODO procesar colisiones
    auto &collBuffer = vdk_physics::PhysicsManager::getInstance()->collisionBuffer;
    while(!collBuffer.empty())
    {
        vdk_physics::CollisionData coll = collBuffer.front();
        collBuffer.pop();
        // TODO propagar los datos de la colison a la escena
        _scenes[coll.sceneId]
            ->_gameObjectList.at(coll.objectUid)
            ->getComponent<vdk_physics::Collider>()
            ->manageCollision(coll);
    }

    // llamar al update de todos los componentes de PHYSICS
    for(auto &it : _scenes)
    {
        updatePhysicsComponentsInScene(it.second);
    }

    // llamar al fixedUpdate de todas las escenas
    for(auto &it : _scenes)
    {
        fixedUpdateScene(it.second);
    }

    // TODO: llamar al tick del modulo de fisicas
}

void EngineCore::render()
{
    // llamar al render de todas las escenas
    for(auto &it : _scenes)
    {
        // llamar al update de todos los componentes RENDER
        renderScene(it.second);
    }

    // llamar al update de todos los componentes UI
    for(auto &it : _scenes)
    {
        // llamar al update de todos los componentes RENDER
        renderUIScene(it.second);
    }

    // TODO: Conexion UI-RENDER ?

    // TODO: llamar al tick del modulo de render
}

void EngineCore::refresh()
{

    // agregar nuevos componentes
    for(auto &it : _scenes)
    {
        addComponentsInScene(it.second);
    }
    // eliminar componentes
    for(auto &it : _scenes)
    {
        deleteComponentsInScene(it.second);
    }
    // cambiar de listas los componentes
    for(auto &it : _scenes)
    {
        changeComponentsEnableStateInScene(it.second);
    }

    // No hace falta hacer flush/refresh en los GameObjects, ya que al no estar recorriendo su lista
    // se agregan y se quitan inmediatamente al llamar a un Destroy/Instantiate

    // gestion de cambios de escenas
    changeScenes();
}

#pragma endregion

#pragma region Metodos de gestion de escenas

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

void EngineCore::changeScenes()
{
}

#pragma endregion

} // namespace vdk_main