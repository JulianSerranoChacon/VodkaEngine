#include "EngineCore.h"

#include "VDK_BasicComponents/BasicComponentsMain.h"

#include "VDK_SceneLoader/SceneCreator.h"

#include <chrono>

#include "VDK_BasicComponents/Collider.h"
#include "VDK_Physics/PhysicDefs.h"
#include "VDK_Physics/PhysicsManager.h"
#include "VDK_Time.h"
#include "VDK_Sound/SoundManager.h"
#include <VDK_Utils/VDK_Time.h>

#include "VDK_BasicComponents/BasicComponentsDefs.h"

#include "VDK_EC/Transform.h"
#include "VDK_BasicComponents/Rigidbody.h"

#include "VDK_UI/UIManager.h"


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
    }

#pragma endregion

  
    void EngineCore::initModules()
    {
        //INIT RENDER
        if(vdk_render::RenderManager::getInstance() == nullptr)
        {
            vdk_render::RenderManager::init();   //lo inicializamos (se inicializa en la cnstructora claro)
        }
        _renderManager = vdk_render::RenderManager::getInstance();



        auto window = vdk_render::RenderManager::getInstance()->getWindow();

        //INIT INPUT
        vdk_input::InputManager::init(window);
        vdk_input::InputManager::getInstance()->generateDefaultActionMap();

        //INIT SOUND
        vdk_sound::SoundManager::init();


        vdk_sound::SoundManager::getInstance()->addSound("../build/assets/sonidos/hombreOceano.mp3", "mp3Test", 
            vdk_sound::SOUNDMODE::TRIDIMENSIONAL, true);

        vdk_sound::VDK_Channel* testCh;

        //vdk_sound::SoundManager::getInstance()->playSound("mp3Test", &testCh);

        //testCh->channelVolume(0.3);
        
        //INIT PHISIC
        vdk_physics::PhysicsManager::init();

    }

    auto window = vdk_render::RenderManager::getInstance()->getWindow();

    // INIT INPUT
    vdk_input::InputManager::init(window);
    vdk_input::InputManager::getInstance()->generateDefaultActionMap();

    // INIT SOUND
    vdk_sound::SoundManager::init();

    // INIT UI
    vdk_UI::UIManager::init();
}

void EngineCore::initComponentFactory()
{
    // creacion del singleton de ComponentFactory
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
    void EngineCore::initComponentFactory()
    {
        //creacion del singleton de ComponentFactory
        vdk_EC::ComponentFactory::init();
    }

    void EngineCore::registerEngineComponents()
    {
        vdk_basic_components::registerEngineComponents();
    }

    void EngineCore::loadConfig()
    {
        std::ifstream file(CONFIG_FILE); 
        
        if (!file) {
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
        std::cout << "prefabsPath: " << _configData["prefabsPath"] << std::endl;

        vdk_physics::PhysicsManager::getInstance()->configCollisionLayers(_configData["collisionLayersPath"]);
    }

    void EngineCore::loadDll()
    {
        _hModule = LoadLibraryA(_configData["gameDllName"].c_str());

        if (!_hModule) {
            std::cerr << "Error al cargar la dll del juego con nombre: " << _configData["gameDllName"]
                << " CodigoError: " << GetLastError() << std::endl;

            return;
        }

        auto miFuncion = reinterpret_cast<void (*)()>(GetProcAddress(_hModule, "registerComponents"));

        if (!miFuncion) {
            std::cerr << "Error al obtener la funcion. Codigo: " << GetLastError() << std::endl;
            FreeLibrary(_hModule);
            return;
        }
        miFuncion();



    }

}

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
    vdk_input::InputManager::close();

    vdk_render::RenderManager::close();

    vdk_sound::SoundManager::close();

    vdk_UI::UIManager::close();
}

void EngineCore::freeScenes()
{
    vdk_debug::log("deleting scenes..");
    for(auto &pair : _scenes)
    void EngineCore::loadFirstScene()
    {
        loadScene(_configData["firstSceneName"]);
    }

    void EngineCore::runMainLoop()
    {
        //para medir el tiempo
        std::chrono::time_point<std::chrono::high_resolution_clock> lastTime;
        std::chrono::time_point<std::chrono::high_resolution_clock> currTime;


        std::chrono::time_point<std::chrono::high_resolution_clock> lastFixedTime;
        std::chrono::time_point<std::chrono::high_resolution_clock> currFixedTime;


        //obtener el tiempoActual
        currTime = std::chrono::high_resolution_clock::now();
        currFixedTime = std::chrono::high_resolution_clock::now();

        double fixedUpdateDelay = 0;

        _running = true;

        //bucle principal
        while(_running && !vdk_input::InputManager::getInstance()->getQuit())
        {

            lastTime = currTime;
            currTime = std::chrono::high_resolution_clock::now();

            //calcular el delta time
            _deltaTime = (std::chrono::duration_cast<std::chrono::milliseconds>(currTime - lastTime)).count();

            vdk_Utils::Time::setDeltaTime(_deltaTime);

            fixedUpdateDelay += _deltaTime;

            uint8_t fixedUpdateCount = 0;
            
            //ejecutar los fixedUpdate que esten atrasados
            while(fixedUpdateDelay >= FIXED_DELTA_TIME) {

                //actualizacion de tiempos del fixed delta time
                lastFixedTime = currFixedTime;
                currFixedTime = std::chrono::high_resolution_clock::now();

                //calcular el fixed delta time
                _fixedDeltaTime = (std::chrono::duration_cast<std::chrono::milliseconds>(currFixedTime - lastFixedTime)).count();

                vdk_Utils::Time::setFixedDeltaTime(_fixedDeltaTime);



                fixedUpdateDelay -= FIXED_DELTA_TIME;
                fixedUpdateCount++;

                fixedUpdate();

                //si hemos llegado al maximo de fixed update por frame
                if (fixedUpdateCount > MAX_FIXED_UPDATE_PER_FRAME) {
                    //salir del bucle 
                    fixedUpdateDelay = 0;
                }
            }
            
            handleEvents();
            vdk_sound::SoundManager::getInstance()->update();

            update();
            lateUpdate();
            render();

            //agrega/quita objetos, actualiza las listas de las escenas, carga/descarga escenas ...
            refresh();
        }

    }

    void EngineCore::freeComponentFactory()
    {
        //borrar el singleton de ComponentFactory
        //IMPORTANTE: debe hacerse antes de liberar la dll
        vdk_EC::ComponentFactory::close();
    }

    void EngineCore::freeDll()
    {
        // Liberar la DLL
        FreeLibrary(_hModule);
    }

    void EngineCore::freeModules()
    {
        vdk_input::InputManager::close();

        // free render
        vdk_render::RenderManager::close();

        vdk_sound::SoundManager::close();

        vdk_physics::PhysicsManager::close();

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

    void EngineCore::loadScene(std::string sceneName)
    {
        _toLoadScenes.push_back(sceneName);

        std::string sceneFile = _configData["scenesPath"] + sceneName;
        std::string prefabsFile = _configData["prefabsPath"] + _configData["prefabsFileName"];

        vdk_scene_loader::SceneCreator sceneCreator = vdk_scene_loader::SceneCreator(sceneFile.c_str(), prefabsFile.c_str());

        vdk_EC::Scene* scene;  

        scene = sceneCreator.createScene();
        
        scene->_name = sceneName;

        vdk_physics::PhysicsManager::getInstance()->createPhysicScene(scene->_name);

        sceneCreator.initializeScene();




        _scenes.insert({sceneName, scene});

        awakeComponentsInScene(scene);
        startComponentsInScene(scene);
        enableComponentsInScene(scene);

        //inicializar la escena
        //sceneCreator.AwakeStartAndEnable();
    }

#pragma region Metodos bucle principal

    void EngineCore::handleEvents()
    {
        //llamar al update del input manager
        vdk_input::InputManager::getInstance()->update();
    }

    void EngineCore::update()
    {
        //llamar al update de todas las escenas
        for (auto& it : _scenes) {
            updateScene(it.second);
        }
    }

    void EngineCore::lateUpdate()
    {
        //llamar al update de todas las escenas
        for (auto& it : _scenes) {
            lateUpdateScene(it.second);
        }
    }

    //primero ejecutamos los update de los componentes necesarios 
    //despues ejecutamos el tick de fisicas, sincronizando los datos necesarios y consumiendo la cola de eventos (llamando a onCollision/onTrigger)
    //orden de ejecucion :
    // 1.fixedUpdate
    // 2.tick de fisicas
    // 3.onCollisionEnter/Exit...
    void EngineCore::fixedUpdate()
    {

        //ACTUALIZACION DE COMPONENTES DE ESCENAS

        // llamar al fixedUpdate de todas las escenas
        for(auto &it : _scenes)
        {
            fixedUpdateScene(it.second);
        }

        // llamar al update de todos los componentes de PHYSICS de todas las escenas
        for (auto& it : _scenes)
        {
            updatePhysicsComponentsInScene(it.second);
        }




        //EJECUCION DEL TICK DE FISICAS, SINCRONIZANDO DATOS Y PROCESANDO EVENTOS

        //sincronizar posiciones entre escena de VDK y escena de Physx
        updatePositionsBeforeFixedUpdate();

        //llamar al tick del motor de fisicas
        vdk_physics::PhysicsManager::getInstance()->UpdatePhysics(true,FIXED_DELTA_TIME);

        //sincronizar posiciones entre escena de VDK y escena de Physx
        updatePositionsAfterFixedUpdate();


        //procesar los eventos de la cola de phisics
        pollPhysicsEvents();

    }

    void EngineCore::render()
    {
        //llamar al render de todas las escenas
        for (auto& it : _scenes) {
            //llamar al update de todos los componentes RENDER
            renderScene(it.second);
        }

        //llamar al update de todos los componentes UI 
        for (auto& it : _scenes) {
            //llamar al update de todos los componentes RENDER
            renderUIScene(it.second);
        }

        _renderManager->renderFrame();

        //TODO: Conexion UI-RENDER ?
    }

    void EngineCore::refresh()
    {

            //agregar nuevos componentes
            for (auto& it : _scenes) {
                addComponentsInScene(it.second);
            }
            //eliminar componentes
            for (auto& it : _scenes) {
                deleteComponentsInScene(it.second);
            }
            //cambiar de listas los componentes 
            for (auto& it : _scenes) {
                changeComponentsEnableStateInScene(it.second);
            }

            //No hace falta hacer flush/refresh en los GameObjects, ya que al no estar recorriendo su lista
            //se agregan y se quitan inmediatamente al llamar a un Destroy/Instantiate


            //gestion de cambios de escenas
            changeScenes();
        }

#pragma endregion

#pragma region Metodos de gestion de escenas

    //llama al update de los componentes UPDATE
    void EngineCore::updateScene(vdk_EC::Scene* scene)
    {
        //obtener la lista de componentes activos de tipo UPDATE
        auto& enabledComponents = scene->_compTypeDataList[(int)vdk_EC::CompType::UPDATE].enabledComponents;

        //ejecutar el update de todos los componentes activos
        for (auto& it : enabledComponents) {
            it.second->update();
        }
    }

    //llama al lateUpdate de los componentes UPDATE
    void EngineCore::lateUpdateScene(vdk_EC::Scene* scene)
    {
        //obtener la lista de componentes activos de tipo UPDATE
        auto& enabledComponents = scene->_compTypeDataList[(int)vdk_EC::CompType::UPDATE].enabledComponents;

        //ejecutar el update de todos los componentes activos
        for (auto& it : enabledComponents) {
            it.second->lateUpdate();
        }
    }

    //llama al fixedUpdate de los componentes UPDATE
    void EngineCore::fixedUpdateScene(vdk_EC::Scene* scene)
    {
        //obtener la lista de componentes activos de tipo UPDATE
        auto& enabledComponents = scene->_compTypeDataList[(int)vdk_EC::CompType::UPDATE].enabledComponents;

        //ejecutar el fixedUpdate de todos los componentes activos
        for (auto& it : enabledComponents) {
            it.second->fixedUpdate();
        }
    }

    void EngineCore::updatePhysicsComponentsInScene(vdk_EC::Scene* scene)
    {
        //obtener la lista de componentes activos de tipo PHYSICS
        auto& enabledComponents = scene->_compTypeDataList[(int)vdk_EC::CompType::PHYSICS].enabledComponents;

        //ejecutar el fixedUpdate de todos los componentes activos
        for (auto& it : enabledComponents) {
            it.second->update();
        }
    }

    void EngineCore::updatePositionsBeforeFixedUpdate()
    {

        // actualizar posiciones de rigidbodies
        for (auto& it : _scenes) {

            //TODO: recorrer tambien los inactivos?

            //recorrer los componentes de fisica activos

            for (auto& comp : it.second->getCompTypeData(vdk_EC::CompType::PHYSICS).enabledComponents) {

                vdk_physics::Collider* collider = dynamic_cast<vdk_physics::Collider*>(comp.second);

                if (collider != nullptr) {
                    collider->updatePhysicTransform();
                }
            }
        }
    }

    void EngineCore::updatePositionsAfterFixedUpdate()
    {
        // actualizar posiciones de transforms
        for (auto& it : _scenes) {

            //TODO: recorrer tambien los inactivos?

            //recorrer los componentes de fisica activos

            for (auto& comp : it.second->getCompTypeData(vdk_EC::CompType::PHYSICS).enabledComponents) {

                vdk_physics::Collider* collider = dynamic_cast<vdk_physics::Collider*>(comp.second);

                if (collider != nullptr) {
                    collider->updateTrasform();
                }
            }
        }
    }

    void EngineCore::pollPhysicsEvents()
    {
        //obtener el buffer de colisiones
        auto& collBuffer = vdk_physics::PhysicsManager::getInstance()->collisionBuffer;

        //procesar todas las colisiones
        while (!collBuffer.empty())
        {
            //obtener colision actual
            vdk_physics::CollisionData coll = collBuffer.front();
            collBuffer.pop();

            //TODO: control de errores en los accesos

            //obtener los 2 objetos involucrados en la colision
            vdk_EC::GameObject* const gameObjectA = _scenes.at(coll.sceneId)->_gameObjectList.at(coll.objectUid);
            vdk_EC::GameObject* const gameObjectB = _scenes.at(coll.sceneId)->_gameObjectList.at(coll.otherUid);
            

            //obtener la info de la colision para cada objeto

            //objeto colision de A
            vdk_physics::Collision collisionA;
            collisionA.other = gameObjectB;
            collisionA.transform = gameObjectB->getComponent<vdk_EC::Transform>();
            collisionA.rigidBody = gameObjectB->getComponent<vdk_physics::RigidBody>();
            collisionA.angularVelocity = coll.angularVelocity;
            collisionA.linearVelocity = coll.linearVelocity;

            //objeto colision de B
            /*
            vdk_physics::Collision collisionB;
            collisionB.other = gameObjectA;
            collisionB.transform = gameObjectA->getComponent<vdk_EC::Transform>();
            collisionB.rigidBody = gameObjectA->getComponent<vdk_physics::RigidBody>();
            collisionB.angularVelocity = coll.angularVelocity;
            collisionB.linearVelocity = coll.linearVelocity;
            */

            //llamar al metodo correspondiente de ambos objetos
            //NOTA: se les pasa la direccion de la pila de collisionA/B , que se destruira despues, nunca copiarla para uso posterior
            switch (coll.type)
            {
            case vdk_physics::CollisonType::COLLISON_ENTER:

                for (auto& c : gameObjectA->getAllComponents()) {
                    c->onCollisionEnter(&collisionA);
                }
                /*
                for (auto& c : gameObjectB->getAllComponents()) {
                    c->onCollisionEnter(&collisionB);
                }
                */

                break;
            case vdk_physics::CollisonType::COLLISON_EXIT:

                for (auto& c : gameObjectA->getAllComponents()) {
                    c->onCollisionExit(&collisionA);
                }
                /*
                for (auto& c : gameObjectB->getAllComponents()) {
                    c->onCollisionExit(&collisionB);
                }
                */

                break;
            case vdk_physics::CollisonType::TRIGGER_ENTER:

                for (auto& c : gameObjectA->getAllComponents()) {
                    c->onTriggerEnter(&collisionA);
                }

                break;
            case vdk_physics::CollisonType::TRIGGER_EXIT:

                for (auto& c : gameObjectA->getAllComponents()) {
                    c->onTriggerExit(&collisionA);
                }


                break;
            default:
                break;
            }

        }
    }

    //llama al tick de todos los componentes de RENDER
    void EngineCore::renderScene(vdk_EC::Scene* scene)
    {
        //obtener la lista de componentes activos de tipo RENDER
        auto& enabledComponents = scene->_compTypeDataList[(int)vdk_EC::CompType::RENDER].enabledComponents;

        //ejecutar el update de todos los componentes activos
        for (auto& it : enabledComponents) {
            it.second->update();
        }
    }

    //llama al tick de todos los componentes de UI
    void EngineCore::renderUIScene(vdk_EC::Scene* scene)
    {
        //obtener la lista de componentes activos de tipo UI
        auto& enabledComponents = scene->_compTypeDataList[(int)vdk_EC::CompType::UI].enabledComponents;

        //ejecutar el update de todos los componentes activos
        for (auto& it : enabledComponents) {
            it.second->update();
        }
    }


    //REFRESH

    void EngineCore::addComponentsInScene(vdk_EC::Scene* scene)
    {
        for (auto& it : scene->_compTypeDataList) {
            scene->addComponents(it.enabledComponents, it.disabledComponents, it.newComponents);
            it.newComponents.clear();
        }
    }

    void EngineCore::deleteComponentsInScene(vdk_EC::Scene* scene)
    {
        for (auto& it : scene->_compTypeDataList) {
            scene->deleteComponents(it.enabledComponents, it.disabledComponents,it.toBeDeleted);
            it.toBeDeleted.clear();
        }
    }

    void EngineCore::changeComponentsEnableStateInScene(vdk_EC::Scene* scene)
    {
        for (auto& it : scene->_compTypeDataList) {
            scene->changeEnableStateComponents(it.enabledComponents, it.disabledComponents,it.toChangeEnableState);
            it.toChangeEnableState.clear();
        }
    }

   

    void EngineCore::changeScenes()
    {
    }

    void EngineCore::awakeComponentsInScene(vdk_EC::Scene* scene)
    {
        for (auto& list : scene->_compTypeDataList) {

            for (auto& c : list.newComponents) {
                c->awake();
            }
        }

    }

    void EngineCore::startComponentsInScene(vdk_EC::Scene* scene)
    {
        for (auto& list : scene->_compTypeDataList) {

            for (auto& c : list.newComponents) {
                c->start();
            }
        }
    }

    void EngineCore::enableComponentsInScene(vdk_EC::Scene* scene)
    {
        for (auto& list : scene->_compTypeDataList) {

            for (auto& c : list.newComponents) {

                if (c->isEnabled() && c->getGameObject()->isActive() && c->getGameObject()->isActiveInHierarchy()) {

                    c->onEnable();
                }
            }
        }
    }

#pragma endregion

} // namespace vdk_main