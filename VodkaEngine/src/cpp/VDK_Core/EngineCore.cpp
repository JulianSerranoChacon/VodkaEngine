#include "EngineCore.h"

#include "VDK_BasicComponents/BasicComponentsMain.h"

#include "VDK_SceneLoader/SceneCreator.h"

#include "VDK_Window/Window.h"

#include <fstream>
#include <sstream>

#include <chrono>
#include <windows.h>
#include <SDL_messagebox.h>

#include "VDK_BasicComponents/Collider.h"
#include "VDK_Physics/PhysicsManager.h"
#include "VDK_Utils/VDK_Time.h"
#include "VDK_Sound/SoundManager.h"
#include "VDK_UI/UIManager.h"

#include <VDK_Input/InputManager.h>
#include <VDK_Render/RenderManager.h>

#include "VDK_BasicComponents/BasicComponentsDefs.h"

#include "VDK_EC/Transform.h"
#include "VDK_BasicComponents/Rigidbody.h"


#include "VDK_Debug/DebugMain.h"


#include "VDK_Utils/VdkException.h"

#include "SceneManager.h"

#include "VDK_EC/Scene.h"

#include <VDK_EC/ComponentFactory.h>


#include <VDK_Utils/VDK_Time.h>



using namespace vdk_scene_loader;
using namespace vdk_debug;
using namespace vdk_input;
using namespace vdk_render;
using namespace vdk_sound;
using namespace vdk_EC;
using namespace vdk_basic_components;

using std::string;



namespace vdk_core
{


//no son publicos pero son los unicos pensados para llamarse desde fuera
#pragma region Metodos publicos

void EngineCore::initEngine()
{
	try {

		initModules();
		initComponentFactory();
		registerEngineComponents();
		loadConfig();
	}
	catch (vdk_Utils::VdkException& e) {
		//Chequear si hay un componentFactory creado, si es asi, liberarlo
		if (ComponentFactory::getInstance()) {
			freeComponentFactory();
		}
		freeEngine();

		throw vdk_Utils::FatalVdkError(e.what(),e.getLocation());
	}
}

void EngineCore::loadGame()
{
	try {
		loadDll();
		loadFirstScene();
	}
	catch (vdk_Utils::VdkException& e) {

		//Limpiamos el mapa de acciones por si no se ha eliminado alguna
		vdk_input::InputManager::getInstance()->_actionMap.freeActions();
		vdk_input::InputManager::getInstance()->unregisterWindowFocusEvents();
		freeScenes();
		freeComponentFactory();

		//no liberar la dll, por si el error es de la dll del juego

		freeEngine();
		throw vdk_Utils::FatalVdkError(e.what(),e.getLocation());
	}
}

void EngineCore::runEngine()
{
	try
	{
		runMainLoop();
	}
	catch (vdk_Utils::VdkException& e)
	{
		vdk_debug::error( e.what(), e.getLocation() );
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "ERROR", e.what(), nullptr);
	}
}

void EngineCore::freeGame()
{
	//Limpiamos el mapa de acciones por si no se ha eliminado alguna
	vdk_input::InputManager::getInstance()->_actionMap.freeActions();
	vdk_input::InputManager::getInstance()->unregisterWindowFocusEvents();
	freeScenes();
	// se quita el registro de los componentes del juego
	unregisterProjectComponents();
	// se quita la dll y despues el registro de los componentes del motor
	freeDll();
	freeComponentFactory();
}

void EngineCore::freeEngine()
{
	freeModules();
}

#pragma endregion

#pragma region Metodos de inicializacion

void EngineCore::initModules()
{
	try
	{

		// INIT RENDER
		vdk_render::RenderManager::init(); 

		_renderManager = vdk_render::RenderManager::getInstance();

		auto window = vdk_render::RenderManager::getInstance()->getWindow();

		// INIT INPUT
		vdk_input::InputManager::init( window );

		// INIT SOUND
		vdk_sound::SoundManager::init();


		//INIT PHISIC
		vdk_physics::PhysicsManager::init();

		//INIT UI
		vdk_UI::UIManager::init(window);
		
		// INIT TIME
		vdk_Utils::Time::init();

		// INIT SCENE MANAGER
		vdk_core::SceneManager::init();

		_sceneManager = vdk_core::SceneManager::getInstance();
	}
	catch (vdk_Utils::VdkException e)
	{
		throw;
	}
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

void EngineCore::unregisterEngineComponents()
{
	vdk_basic_components::unregisterEngineComponents();
}

void EngineCore::unregisterProjectComponents()
{
	auto miFuncion = reinterpret_cast<void (*)()>(GetProcAddress(_hModule, "unregisterComponents"));

	// No hace falta hacer comprobacion de la existencia de "unregisterComponents", pues esta se hizo en loadDll()
	//Sin embargo, vamos a hacerla para evitar excepciones descontroladas

	if (!miFuncion)
	{
		std::string error2 = "Error al obtener la funcion. Codigo: " + std::to_string(GetLastError());
		FreeLibrary(_hModule);
		throw vdk_Utils::FatalVdkError(error2.c_str());
	}

	miFuncion();
}

void EngineCore::loadConfig()
{
	std::ifstream file( CONFIG_FILE );

	if (!file)
	{
		throw vdk_Utils::FatalVdkError( "No se pudo abrir el archivo de configuracion." );
	}

	std::string line;

	while (std::getline( file, line ))
	{
		std::istringstream iss( line );
		std::string key, value;

		if (std::getline( iss, key, ':' ) && std::getline( iss >> std::ws, value ))
		{
			_configData[key] = value;
		}
	}

	file.close();

	vdk_physics::PhysicsManager::getInstance()->configCollisionLayers( _configData["collisionLayersPath"] );

    // Acceder a los valores leidos

	#ifdef _DEBUG
	log(getLoc(), "gameDllNameDebug: {}\nfirstSceneName: {}\nscenesPath: {}\nprefabsPath: {}",
		_configData["gameDllNameDebug"], _configData["firstSceneName"], _configData["scenesPath"], _configData["prefabsPath"]);
	#endif
}

void EngineCore::loadDll()
{
	#ifdef _DEBUG
	_hModule = LoadLibraryA( _configData["gameDllNameDebug"].c_str() );
	#else
	_hModule = LoadLibraryA( _configData["gameDllNameRelease"].c_str() );
	#endif
	if (!_hModule)
	{
#ifdef _DEBUG
		std::string error = "Error al cargar la dll del juego con nombre: " +
			_configData["gameDllNameDebug"] + " CodigoError: " + std::to_string( GetLastError() );
#else
		std::string error = "Error al cargar la dll del juego con nombre: " +
			_configData["gameDllNameRelease"] + " CodigoError: " + std::to_string(GetLastError());
#endif
		throw vdk_Utils::FatalVdkError( error.c_str() );
	}

	auto miFuncion = reinterpret_cast<void (*)()>(GetProcAddress( _hModule, "registerComponents" ));

	auto miFuncion2 = reinterpret_cast<void (*)()>(GetProcAddress(_hModule, "unregisterComponents"));

	if (!miFuncion || !miFuncion2)
	{
		std::string error2 = "Error al obtener la funcion. Codigo: " + std::to_string( GetLastError() );
		FreeLibrary( _hModule );
		throw vdk_Utils::FatalVdkError( error2.c_str() );
	}
	miFuncion();
}

void EngineCore::loadFirstScene()
{
	try {
		//asignar el engine core al scene manager
		_sceneManager->setEngineCore(this);
		//SceneManager::setEngineCore(this);


		//creamos la escena _persistentScene
		_persistentScene = new Scene();
		_persistentScene->_name = std::nullopt;

		//agregar escena de fisicas a _persistentScene
		vdk_physics::PhysicsManager::getInstance()->createPhysicScene(std::nullopt);


		//CREAR LA ESCENA DE PREFABS

		//TODO: gestion de errores si no se encuentran las rutas de prefabs

		//obtener rutas de prefabs
		string prefabsFile = _configData["prefabsPath"] + _configData["prefabsFileName"];
		string prefabsSceneName = _configData["prefabsFileName"];

		//crear un scene creator 
		SceneCreator sceneCreator = SceneCreator(prefabsFile.c_str());


		//creamos la escena
		Scene* prefabsScene = sceneCreator.createScene();
		prefabsScene->_name = prefabsSceneName;


		//nada mas crear la escena, la agregamos a prefabsScene por si ocurren excepciones

		//settear la escena como la escena de prefabs (para poder asignar las referencias de los prefabs)
		Scene::setPrefabsScene(prefabsScene);

		//la escena de prefabs no necesita escena de fisicas

		//llamamos al initSerialized fields de los componentes
		sceneCreator.initializeScene();
		

		//TODO: parametros en el fichero .cfg para decicdir si mantener cargada la primera escena
		activeScene(_configData["firstSceneName"]);



		//REFRESH SCENES
		refreshLoadScenes();

		refreshAddScenes();

		refreshChangeEnableState();

		refreshChangeSceneObjects();

		refreshDeleteScenes();

		

	}
	catch (vdk_Utils::VdkException e) {
		throw;
	}
}

#pragma endregion


void EngineCore::runMainLoop()
{
	try {

		//para medir el tiempo
		std::chrono::time_point<std::chrono::high_resolution_clock> lastTime;
		std::chrono::time_point<std::chrono::high_resolution_clock> currTime;


		std::chrono::time_point<std::chrono::high_resolution_clock> lastFixedTime;
		std::chrono::time_point<std::chrono::high_resolution_clock> currFixedTime;

		// obtener el tiempoActual
		currTime = std::chrono::high_resolution_clock::now();
		currFixedTime = std::chrono::high_resolution_clock::now();


		double fixedUpdateDelay = 0;		

		// bucle principal
		while (!vdk_input::InputManager::getInstance()->getQuit())
		{

			lastTime = currTime;
			currTime = std::chrono::high_resolution_clock::now();

			// calcular el delta time
			// esto te lo da en milisegundos
			//_deltaTime = (std::chrono::duration_cast<std::chrono::milliseconds>(currTime - lastTime)).count(); 
			//esto en segundos (lo q usa ogre)
			_deltaTime = (std::chrono::duration<float>( currTime - lastTime )).count();

			vdk_Utils::Time::getInstance()->setDeltaTime( _deltaTime );

			fixedUpdateDelay += _deltaTime;

			uint8_t fixedUpdateCount = 0;

			// ejecutar los fixedUpdate que esten atrasados
			while (fixedUpdateDelay >= FIXED_DELTA_TIME)
			{
				//actualizacion de tiempos del fixed delta time
				lastFixedTime = currFixedTime;
				currFixedTime = std::chrono::high_resolution_clock::now();

				//calcular el fixed delta time
				_fixedDeltaTime = (std::chrono::duration<float>(currFixedTime - lastFixedTime)).count();

				vdk_Utils::Time::getInstance()->setFixedDeltaTime( _fixedDeltaTime );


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

			// agrega/quita objetos, actualiza las listas de las escenas, carga/descarga escenas ...
			refresh();
		}
	}
	catch (...) {
		throw;
	}

}


#pragma region Metodos de cierre

void EngineCore::freeComponentFactory()
{
	// IMPORTANTE: debe hacerse DESPUES de quitar el registro de los componentes de los juegos y liberar la dll
	// se quita el registro de los componentes del motor
	unregisterEngineComponents();

	// borrar el singleton de ComponentFactory
	vdk_EC::ComponentFactory::close();
}

void EngineCore::freeDll()
{
	// Liberar la DLL
	FreeLibrary( _hModule );
	_hModule = nullptr;
}

void EngineCore::freeModules()
{
	SceneManager::close();

	vdk_input::InputManager::close();

	vdk_UI::UIManager::close();

	vdk_render::RenderManager::close();

	vdk_sound::SoundManager::close();

	vdk_physics::PhysicsManager::close();
	
	vdk_Utils::Time::close();
}

void EngineCore::freeScenes()
{

	log(getLoc(), "deleting scenes about to be loaded...");
	_loadedScenes.clear();
	log(getLoc(), "deleting scenes about to be activated...");
	_toActiveScenes.clear();
	log(getLoc(), "deleting scenes about to be deactivated...");
	for (auto& it : _toDesactiveScenes)
	{
		auto e = it.second;
		auto ae = _activeScenes.find(it.second->getName().value());
		if (ae != _activeScenes.end())
			_activeScenes.erase(ae);

		log(getLoc(), "deleting scene {}", e->_name.value());
		delete e;
	}

    log(getLoc(), "deleting loaded scenes...");
    for (auto& e : _loadedScenes) {

        log(getLoc(), "deleting scene {}", e.second->_name.value());
        delete e.second; // Libera el objeto en memoria
    }
    log(getLoc(), "loaded scenes deleted\n");


    log(getLoc(), "deleting active scenes...");
    for(auto &e : _activeScenes)
    {
        log(getLoc(), "deleting scene {}", e.second->_name.value());
        delete e.second; // Libera el objeto en memoria
    }
    _activeScenes.clear();
    log(getLoc(), "active scenes deleted\n");


	log(getLoc(), "deleting persistentScene...");
	delete _persistentScene;
	_persistentScene = nullptr;
	log(getLoc(), "persistent scene deleted \n");



	log(getLoc(), "deleting prefabs...");
	if (Scene::getPrefabsScene()) {
		delete Scene::getPrefabsScene();
	}
	Scene::setPrefabsScene(nullptr);
	log(getLoc(), "prefabs deleted \n");

}


#pragma endregion


#pragma region Metodos de carga y descarga de escenas

void EngineCore::loadScene(const std::string& sceneName)
{
	try{
		
		//si la escena ya figura como cargada, no hacemos nada
		if (_loadedScenes.find(sceneName) != _loadedScenes.end()) {
			return;
		}
	
		//TODO: gestion de errores si no se encuentran las rutas de escenas o prefabs
	
	
		//obtener rutas de escenas y prefabs
		string sceneFile = _configData["scenesPath"] + sceneName;
	
		//crear un scene creator con las rutas
		SceneCreator sceneCreator =  SceneCreator(sceneFile.c_str());
	
		//creamos la escena
		Scene* scene = sceneCreator.createScene();
		scene->_name = sceneName;
	

		//nada mas crear la escena, la agregamos a la lista por si ocurren excepciones

		//agregamos la escena como cargada
		_loadedScenes.insert({ sceneName, scene });
	
		vdk_physics::PhysicsManager::getInstance()->createPhysicScene(scene->_name);
	
		
		
		//llamamos al initSerialized fields de los componentes
		sceneCreator.initializeScene();

		//despues de inicializar las referencias, reasignamos los UIDs de la escena, para que no colisionen con los de escenas anteriores
		sceneCreator.setUIDs();
		

		


		
	}
	catch (vdk_Utils::VdkException e) {

		throw;
	}

}



void EngineCore::activeScene(const std::string& sceneName, bool useLoaded)
{
	//si la escena se iba a desactivar, se cancela
	auto des = _toDesactiveScenes.find(sceneName);
	if (des != _toDesactiveScenes.end())
	{
		_toDesactiveScenes.erase(des);
	}

    //si la escena ya estaba activa ,  no hacemos nada
    if (_activeScenes.find(sceneName) != _activeScenes.end()) {

        return;
    }


	//si la escena esta encolada para activar, tampoco hacemos nada
	
	if (_toActiveScenes.find(sceneName) != _toActiveScenes.end()) {

		return;
	}


    auto it = _loadedScenes.find(sceneName);

    //si la escena no estaba cargada, la agregamos a la lista de escenas a cargar
    if (it == _loadedScenes.end()) {

		_toLoadScenes.insert(sceneName);	//como es un set, si ya la habían mandado cargar no pasa nada
    }
	_toActiveScenes.insert({ sceneName, useLoaded });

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

    //liberar memoria de la escena
    delete scene;

}

void EngineCore::desactiveScene(const std::string& sceneName)
{
	//si está a punto de ser activada, ahora ya no
	auto act = _toActiveScenes.find(sceneName);
	if (act != _toActiveScenes.end())
	{
		_toActiveScenes.erase(act);
		if (_toLoadScenes.find(sceneName) != _toLoadScenes.end())	//y si se iba a cargar, ahora ya no
		{
			_toLoadScenes.erase(_toLoadScenes.find(sceneName));
		}
	}

    auto it = _activeScenes.find(sceneName);

    //si la escena no esta activa, no hacemos nada
    if (it == _activeScenes.end()) {
        return;
    }

	//si la escena estaba marcada para ser reiniciada, no la reiniciamos
	if (_toRestartScenes.find(sceneName) != _toRestartScenes.end()) {
		_toRestartScenes.erase(_toRestartScenes.find(sceneName));
		return;
	}


	//si la escena ya estaba marcada para desactivar, no hacemos nada (el insert se ignora)
    //agregamos la escena a la lista de escenas a desactivar
    _toDesactiveScenes.insert({sceneName,it->second });
}

void EngineCore::restartScene(const std::string& sceneName)
{
	//si la escena no esta activa, no hacemos nada
	auto it = _activeScenes.find(sceneName);

	if (it == _activeScenes.end()) {
		return;
	}


	//si la escena estaba marcada para ser desactivada no hacemos nada
	if (_toRestartScenes.find(sceneName) != _toRestartScenes.end()) {
		return;
	}

	if (_loadedScenes.find(sceneName) == _loadedScenes.end())	//si no está cargada
	{
		//la cargamos
		_toLoadScenes.insert(sceneName);
	}

	//agregamos la escena a la lista de escenas a reiniciar
	_toRestartScenes.insert({ sceneName,it->second });
}



#pragma endregion


#pragma region cambio de objetos entre escenas


void EngineCore::changeGameObjectScene(vdk_EC::GameObject* gameObject, const std::optional<std::string>& newSceneName)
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
	changeGameObjectScene(gameObject);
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

//primero ejecutamos los update de los componentes necesarios 
//despues ejecutamos el tick de fisicas, sincronizando los datos necesarios y consumiendo la cola de eventos (llamando a onCollision/onTrigger)
//orden de ejecucion :
// 1.fixedUpdate
// 2.tick de fisicas
// 3.onCollisionEnter/Exit...
void EngineCore::fixedUpdate()
{

	//ACTUALIZACION DE COMPONENTES DE ESCENAS
	try {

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


		//EJECUCION DEL TICK DE FISICAS, SINCRONIZANDO DATOS Y PROCESANDO EVENTOS

		//sincronizar posiciones entre escena de VDK y escena de Physx
		updatePositionsBeforeFixedUpdate();


		//llamar al tick del motor de fisicas
		vdk_physics::PhysicsManager::getInstance()->UpdatePhysics( true, vdk_Utils::Time::getInstance()->getFixedDeltaTime());

		//sincronizar posiciones entre escena de VDK y escena de Physx
		updatePositionsAfterFixedUpdate();


		//procesar los eventos de la cola de phisics
		pollPhysicsEvents();
	}
	catch (std::exception& e) {
		throw vdk_Utils::VdkException(e.what());
	}

}


void EngineCore::render()
{
	try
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
	catch (vdk_Utils::VdkException e)
	{
		throw;
	}

}


void EngineCore::refresh()
{


	refreshAddComponents();

	refreshDeleteComponents();

	refreshChangeEnableState();

	refreshChangeSceneObjects();

	refreshDeleteGameObjects();

	refreshDeleteScenes();

	refreshLoadScenes();

	refreshAddScenes();

	refreshRestartScenes();
	
}

#pragma endregion


#pragma region Metodos de gestion de escenas

#pragma region Actualizacion de escenas



// llama al update de los componentes GAMEPLAY
void EngineCore::updateScene( vdk_EC::Scene* scene )
{
	// obtener la lista de componentes activos de tipo GAMEPLAY
	auto& enabledComponents =
		scene->_compTypeDataList[(int)vdk_EC::CompType::GAMEPLAY].enabledComponents;

	// ejecutar el update de todos los componentes activos
	for (auto& it : enabledComponents)
	{
		if (isComponentEnabledAndAlive(it.second)) {

			it.second->update();
		}
	}
}

// llama al lateUpdate de los componentes GAMEPLAY
void EngineCore::lateUpdateScene( vdk_EC::Scene* scene )
{
	// obtener la lista de componentes activos de tipo GAMEPLAY
	auto& enabledComponents =
		scene->_compTypeDataList[(int)vdk_EC::CompType::GAMEPLAY].enabledComponents;

	// ejecutar el update de todos los componentes activos
	for (auto& it : enabledComponents)
	{
		if (isComponentEnabledAndAlive(it.second)) {

			it.second->lateUpdate();
		}
	}
}

// llama al fixedUpdate de los componentes GAMEPLAY
void EngineCore::fixedUpdateScene( vdk_EC::Scene* scene )
{
	// obtener la lista de componentes activos de tipo GAMEPLAY
	auto& enabledComponents =
		scene->_compTypeDataList[(int)vdk_EC::CompType::GAMEPLAY].enabledComponents;

	// ejecutar el fixedUpdate de todos los componentes activos
	for (auto& it : enabledComponents)
	{
		if (isComponentEnabledAndAlive(it.second)) { //NOTA: aunque sea el primer metodo en llamarse del bucle, hay que comprobarlo, porque se puede llamar varias veces al fixed update y en alguna anterior se pueden haber destruido/desactivado objetos
			it.second->fixedUpdate();
		}
	}
}

void EngineCore::updatePhysicsComponentsInScene( vdk_EC::Scene* scene )
{
	// obtener la lista de componentes activos de tipo PHYSICS
	auto& enabledComponents =
		scene->_compTypeDataList[(int)vdk_EC::CompType::PHYSICS].enabledComponents;

	// ejecutar el fixedUpdate de todos los componentes activos
	for (auto& it : enabledComponents)
	{
		if (isComponentEnabledAndAlive(it.second)) {
			it.second->update();
		}
	}
}

// llama al tick de todos los componentes de RENDER
void EngineCore::renderScene( vdk_EC::Scene* scene )
{
	// obtener la lista de componentes activos de tipo RENDER
	auto& enabledComponents =
		scene->_compTypeDataList[(int)vdk_EC::CompType::RENDER].enabledComponents;

	// ejecutar el update de todos los componentes activos
	for (auto& it : enabledComponents)
	{
		if (isComponentEnabledAndAlive(it.second)) {

			it.second->update();
		}
	}
}

// llama al tick de todos los componentes de UI
void EngineCore::renderUIScene( vdk_EC::Scene* scene )
{
	// obtener la lista de componentes activos de tipo UI
	auto& enabledComponents = scene->_compTypeDataList[(int)vdk_EC::CompType::UI].enabledComponents;

	// ejecutar el update de todos los componentes activos
	for (auto& it : enabledComponents)
	{
		if (isComponentEnabledAndAlive(it.second)) {

			it.second->update();
		}
	}
}


#pragma endregion


#pragma region Refresh de escenas


// REFRESH

void EngineCore::deleteGameObjectsInScene(vdk_EC::Scene* scene)
{
	for (auto& id : scene->_gameObjectsToBeDeleted) {

		auto gameObject = scene->_gameObjectList.find(id);

		if (gameObject != scene->_gameObjectList.end()) {
			delete gameObject->second;
			scene->_gameObjectList.erase(gameObject);
		}

	}
	scene->_gameObjectsToBeDeleted.clear();
}

void EngineCore::addComponentsInScene( vdk_EC::Scene* scene )
{
	for (auto& it : scene->_compTypeDataList)
	{
		scene->addComponents( it.enabledComponents, it.disabledComponents, it.newComponents );
		it.newComponents.clear();
	}
}

void EngineCore::deleteComponentsInScene( vdk_EC::Scene* scene )
{
	for (auto& it : scene->_compTypeDataList)
	{
		scene->deleteComponents( it.enabledComponents, it.disabledComponents, it.toBeDeleted );
		it.toBeDeleted.clear();
	}
}

void EngineCore::changeComponentsEnableStateInScene( vdk_EC::Scene* scene )
{
	for (auto& it : scene->_compTypeDataList)
	{
		scene->changeEnableStateComponents( it.enabledComponents, it.disabledComponents,
											it.toChangeEnableState );
		it.toChangeEnableState.clear();
	}
}



#pragma endregion


#pragma region initialize componentes in scene

void EngineCore::awakeComponentsInScene(vdk_EC::Scene *scene)
{
    for(auto &list : scene->_compTypeDataList)
    {
        for(auto &it : list.enabledComponents)
        {
			auto& c = it.second;

            c->awake();
        }

		for (auto& it : list.disabledComponents)
		{
			auto& c = it.second;

			c->awake();
		}
    }
}

void EngineCore::startComponentsInScene( vdk_EC::Scene* scene )
{
    for(auto &list : scene->_compTypeDataList)
    {
		for (auto& it : list.enabledComponents)
		{
			auto& c = it.second;

			c->start();
		}

		for (auto& it : list.disabledComponents)
		{
			auto& c = it.second;

			c->start();
		}
    }
}

void EngineCore::enableComponentsInScene( vdk_EC::Scene* scene )
{
    for(auto &list : scene->_compTypeDataList)
    {
		for (auto& it : list.enabledComponents)
		{
			auto& c = it.second;


			//solo llamamos al on enable si corresponde
			if (c->isEnabled() && c->getGameObject()->isActive() &&
				c->getGameObject()->isActiveInHierarchy())
			{

				c->onEnable();
			}
		}

		for (auto& it : list.disabledComponents)
		{
			auto& c = it.second;


			//solo llamamos al on enable si corresponde
			if (c->isEnabled() && c->getGameObject()->isActive() &&
				c->getGameObject()->isActiveInHierarchy())
			{

				c->onEnable();
			}
		}

    }
}


#pragma endregion


void EngineCore::updatePositionsBeforeFixedUpdate()
{

	// actualizar posiciones de rigidbodies
	for (auto& it : _activeScenes) {

		updatePositionsBeforeFixedUpdateInScene(it.second);
	}

	updatePositionsBeforeFixedUpdateInScene(_persistentScene);

}

void EngineCore::updatePositionsAfterFixedUpdate()
{
	// actualizar posiciones de transforms
	for (auto& it : _activeScenes) {
		updatePositionsAfterFixedUpdateInScene(it.second);
	
	}

	updatePositionsAfterFixedUpdateInScene(_persistentScene);

}

void EngineCore::updatePositionsBeforeFixedUpdateInScene(vdk_EC::Scene* scene)
{

	//TODO: recorrer tambien los inactivos?

	//recorrer los componentes de fisica activos

	for (auto& comp :scene->getCompTypeData(vdk_EC::CompType::PHYSICS).enabledComponents) {

		vdk_physics::Collider* collider = dynamic_cast<vdk_physics::Collider*>(comp.second);

		if (collider != nullptr) {

			if (isComponentEnabledAndAlive(collider)) {

				collider->updatePhysicTransform();
			}
		
		}
	}
}

void EngineCore::updatePositionsAfterFixedUpdateInScene(vdk_EC::Scene* scene)
{

	//TODO: recorrer tambien los inactivos?

	//recorrer los componentes de fisica activos

	for (auto& comp : scene->getCompTypeData(vdk_EC::CompType::PHYSICS).enabledComponents) {

		vdk_physics::Collider* collider = dynamic_cast<vdk_physics::Collider*>(comp.second);

		if (collider != nullptr) {
			
			if (isComponentEnabledAndAlive(collider)) {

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



		//TODO: control de errores en los accesos (de momento asumimos que las escenas son validas)


		//obtener los 2 objetos involucrados en la colision
		vdk_EC::GameObject* gameObjectA;
		vdk_EC::GameObject* gameObjectB;

		//si la colision ha ocurrido en la escena _pesistentScene
		if (coll.sceneId == std::nullopt) {
			gameObjectA =_persistentScene->_gameObjectList.at(coll.objectUid);
			gameObjectB = _persistentScene->_gameObjectList.at(coll.otherUid);

		}
		else { // si la colision ha ocurrido en alguna de las escenas activas
			gameObjectA = _activeScenes.at(coll.sceneId.value())->_gameObjectList.at(coll.objectUid);
			gameObjectB = _activeScenes.at(coll.sceneId.value())->_gameObjectList.at(coll.otherUid);
		}
	
		
		
		//obtener la info de la colision para cada objeto

		//objeto colision de A
		vdk_physics::Collision collisionA;
		collisionA.other = gameObjectB;
		collisionA.transform = gameObjectB->getComponent<vdk_EC::Transform>();
		collisionA.rigidBody = gameObjectB->getComponent<vdk_physics::RigidBody>();
		collisionA.angularVelocity = coll.angularVelocity;
		collisionA.linearVelocity = coll.linearVelocity;


		//llamar al metodo correspondiente de ambos objetos
		//NOTA: se les pasa la direccion de la pila de collisionA/B , que se destruira despues, nunca copiarla para uso posterior
		switch (coll.type)
		{
		case vdk_physics::CollisonType::COLLISON_ENTER:

			for (auto& c : gameObjectA->getAllComponents()) {
				c->onCollisionEnter( &collisionA );
			}

			break;
		case vdk_physics::CollisonType::COLLISON_EXIT:

			for (auto& c : gameObjectA->getAllComponents()) {
				c->onCollisionExit( &collisionA );
			}

			break;
		case vdk_physics::CollisonType::TRIGGER_ENTER:

			for (auto& c : gameObjectA->getAllComponents()) {
				c->onTriggerEnter( &collisionA );
			}

			break;
		case vdk_physics::CollisonType::TRIGGER_EXIT:

			for (auto& c : gameObjectA->getAllComponents()) {
				c->onTriggerExit( &collisionA );
			}


			break;
		default:
			break;
		}

	}
}

bool EngineCore::isComponentEnabledAndAlive(vdk_EC::Component* component)
{
	return component->isEnabled() && component->getGameObject()->isActive() && component->getGameObject()->isActiveInHierarchy() && //si el componente esta enabled
			component->getGameObject()->isAlive(); //si el gameObject que lo contiene esta vivo
}









#pragma endregion


void EngineCore::refreshDeleteGameObjects()
{
	//destruir los gameObjects de la escena
	for (auto& it : _activeScenes) {
		deleteGameObjectsInScene(it.second);
	}

	deleteGameObjectsInScene(_persistentScene);

}

void EngineCore::refreshAddComponents()
{

	// agregar nuevos componentes
	for (auto& it : _activeScenes)
	{
		addComponentsInScene(it.second);
	}

	addComponentsInScene(_persistentScene);
}

void EngineCore::refreshDeleteComponents()
{
	// eliminar componentes
	for (auto& it : _activeScenes)
	{
		deleteComponentsInScene(it.second);
	}

	deleteComponentsInScene(_persistentScene);
}

void EngineCore::refreshChangeEnableState()
{
	// cambiar de listas los componentes
	for (auto& it : _activeScenes)
	{
		changeComponentsEnableStateInScene(it.second);
	}

	changeComponentsEnableStateInScene(_persistentScene);
}

void EngineCore::refreshChangeSceneObjects()
{
	//cambiar objetos de escenas
	for (auto& it : _toChangeSceneObjects) {

		uid_t uid = it.first;
		std::optional<string> originalSceneName = it.second.first;
		std::optional<string> newSceneName = it.second.second;

		//asumimos que las escenas existen

		Scene* originalScene = nullptr;
		Scene* newScene = nullptr;

		//obtener la escena original

		if (originalSceneName.has_value()) {


			auto sceneIt = _activeScenes.find(originalSceneName.value());

			if (sceneIt != _activeScenes.end()) {
				originalScene = sceneIt->second;
			}
			else { // buscar en las que se van a reiniciar

				auto it = _toRestartScenes.find(originalSceneName.value());

				if (it != _toRestartScenes.end()) {
					originalScene = it->second;
				}



			}

		}
		else {
			originalScene = _persistentScene;
		}

		//si no hemos encontrado la escena, no hacemos nada
		if (originalScene == nullptr) {
			continue;
		}

		//obtener la escena nueva

		if (newSceneName.has_value()) {


			auto sceneIt = _activeScenes.find(newSceneName.value());

			if (sceneIt != _activeScenes.end()) {
				newScene = sceneIt->second;
			}
			else { // buscar en las que se van a cargar

				auto it = _toRestartScenes.find(newSceneName.value());

				if (it != _toRestartScenes.end()) {
					newScene = it->second;
				}

			}

		}
		else {
			newScene = _persistentScene;
		}




		//si no hemos encontrado la escena, no hacemos nada
		if (originalScene == nullptr) {
			continue;
		}



		//quitar el objeto de la escena original
		GameObject* gameObject = originalScene->removeGameOjectFromList(uid);


		//agregarlo a la escena nueva
		newScene->addGameOjectToList(gameObject);


		//settearle la nueva escena al gameObject
		gameObject->_scene = newScene;




	}


	//limpiar la lista de objetos a cambiar de escena
	_toChangeSceneObjects.clear();
}


void EngineCore::refreshDeleteScenes()
{

	//eliminar escenas
	for (auto& e : _toDesactiveScenes) {

		//buscar la escena en la lista de escenas activas
		auto it = _activeScenes.find(e.second->_name.value());

		//si la encontramos (deberiamos encontrarla siempre)
		if (it != _activeScenes.end()) {

			Scene* scene = it->second;

			//vdk_physics::PhysicsManager::getInstance()->setActivePhysicScene((*it).second->_name.value(), false);
			std:: string name = scene->_name.value();
			//la quitamos de la lista de escenas activas
			_activeScenes.erase(it);
			//borramos la escena
			delete scene;
			vdk_physics::PhysicsManager::getInstance()->freePhysicScene(name);
		}
	}

	_toDesactiveScenes.clear();
}

void EngineCore::refreshLoadScenes()
{
	try
	{
		for (auto& it : _toLoadScenes)
		{
			loadScene(it);
		}
		_toLoadScenes.clear();
	}
	catch (...)
	{
		throw;
	}
}

void EngineCore::refreshAddScenes()
{
	//agregar escenas al bucle de ejecucion
	try
	{

		for (auto& it : _toActiveScenes) {

			auto t0 = std::chrono::high_resolution_clock::now();
			Scene* newScene;
			auto loaded = _loadedScenes.find(it.first);
			if (loaded == _loadedScenes.end())
			{
				vdk_Utils::FatalVdkError error("algo ha pasado! la escena no se ha encontrado cargada!");
			}

			if (!it.second)	//no usamos la escena, es decir, hacemos copia
			{
				Scene* originalScene = loaded->second;
				//llamamos al constructor por copia de la escena
				newScene = new Scene(*originalScene);
			}
			else
			{
				newScene = loaded->second;
				_loadedScenes.erase(loaded);
			}

			//agregar la escena a la lista de escenas activas
			_activeScenes.insert({ newScene->_name.value(), newScene });
			vdk_physics::PhysicsManager::getInstance()->setActivePhysicScene(newScene->_name.value(), true);


			//activamos todo
			auto t1 = std::chrono::high_resolution_clock::now();
			log(getLoc(), "Tiempo en copiar escena: {}s", std::to_string(std::chrono::duration<double>(t1 - t0).count()));


			//sacamos los componentes de la lista de newComponents para poder instanciar objetos en el awake,start,onEnable ...
			addComponentsInScene(newScene);
			auto t2 = std::chrono::high_resolution_clock::now();
			log(getLoc(), "Tiempo en poner compnentes: {}s", std::to_string(std::chrono::duration<double>(t2 - t1).count()));

			//llamar al awake/start/onEnable de todos los componentes de la escena
			awakeComponentsInScene(newScene);
			auto t3 = std::chrono::high_resolution_clock::now();
			log(getLoc(), "Tiempo en awake: {}s", std::to_string(std::chrono::duration<double>(t3 - t2).count()));

			startComponentsInScene(newScene);
			auto t4 = std::chrono::high_resolution_clock::now();
			log(getLoc(), "Tiempo en start: {}s", std::to_string(std::chrono::duration<double>(t4 - t3).count()));

			enableComponentsInScene(newScene);
			auto t5 = std::chrono::high_resolution_clock::now();
			log(getLoc(), "Tiempo en onEnable: {}s", std::to_string(std::chrono::duration<double>(t5 - t4).count()));
			log(getLoc(), "Tiempo total activar escena: {}s", std::to_string(std::chrono::duration<double>(t5 - t0).count()));


		
		}

		_toActiveScenes.clear();
	}
	catch (...)
	{
		throw;
	}
}

void EngineCore::refreshRestartScenes()
{


	//reiniciar escenas
	for (auto& e : _toRestartScenes) {

		//ELIMINAR LA ESCENA

		//buscar la escena en la lista de escenas activas
		auto it = _activeScenes.find(e.second->_name.value());
		//si la encontramos (deberiamos encontrarla siempre)
		if (it != _activeScenes.end()) {

			Scene* scene = it->second;
			auto name = scene->getName();

			//la quitamos de la lista de escenas activas
			_activeScenes.erase(it);
			//borramos la escena
			delete scene;

			vdk_physics::PhysicsManager::getInstance()->freePhysicScene(name);
		}
		else {

			warning(vdk_debug::getLoc(), "No se encontro escena con el nombre: {}", e.second->_name.value());
		}


		//VOLVER A ACTIVAR LA ESCENA (ya cargada)
		Scene* newScene = _loadedScenes.find(e.first)->second;

		//crear la escena fisica 
		vdk_physics::PhysicsManager::getInstance()->createPhysicScene(newScene->_name);

		auto t1 = std::chrono::high_resolution_clock::now();
		//sacamos los componentes de la lista de newComponents para poder instanciar objetos en el awake,start,onEnable ...
		addComponentsInScene(newScene);
		auto t2 = std::chrono::high_resolution_clock::now();
		log(getLoc(), "Tiempo en poner compnentes: {}s", std::to_string(std::chrono::duration<double>(t2 - t1).count()));

		//llamar al awake/start/onEnable de todos los componentes de la escena
		awakeComponentsInScene(newScene);
		auto t3 = std::chrono::high_resolution_clock::now();
		log(getLoc(), "Tiempo en awake: {}s", std::to_string(std::chrono::duration<double>(t3 - t2).count()));

		startComponentsInScene(newScene);
		auto t4 = std::chrono::high_resolution_clock::now();
		log(getLoc(), "Tiempo en start: {}s", std::to_string(std::chrono::duration<double>(t4 - t3).count()));

		enableComponentsInScene(newScene);
		auto t5 = std::chrono::high_resolution_clock::now();
		log(getLoc(), "Tiempo en onEnable: {}s", std::to_string(std::chrono::duration<double>(t5 - t4).count()));
		log(getLoc(), "Tiempo total activar escena: {}s", std::to_string(std::chrono::duration<double>(t5 - t1).count()));


		//agregar la escena a la lista de escenas activas
		_activeScenes.insert({ newScene->_name.value(),newScene });
		_loadedScenes.erase(_loadedScenes.find(e.first));

		vdk_physics::PhysicsManager::getInstance()->setActivePhysicScene(newScene->_name.value(), true);
	}

	_toRestartScenes.clear();


}




} // namespace vdk_core