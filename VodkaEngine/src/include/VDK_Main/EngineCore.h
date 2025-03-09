#pragma once
#ifndef ENGINE_CORE_H
#define ENGINE_CORE_H


#include "VDK_Input/InputManager.h"
#include "VDK_Physics/PhysicsMain.h"
#include "VDK_Render/RenderMain.h"
#include "VDK_Render/RenderManager.h"
#include "VDK_Scripting/ScriptingMain.h"
#include "VDK_Sound/SoundMain.h"
#include "VDK_UI/UI_Main.h"
#include "VDK_SceneLoader/SceneLoaderMain.h"
#include "VDK_EC/EC_Main.h"



//Test del wrapper de window
#include "VDK_Render/Window.h"

//para leer la configuracion
#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>

//para la dll del juego
#include <Windows.h>



#include <VDK_EC/ComponentFactory.h>
#include <VDK_EC/Scene.h>


namespace vdk_main {


/**
* @class EngineCore
* @brief Clase que se encarga del manejo principal del motor
* 
* Se encarga de inicializar los modulos del motor, cargar la dll del juego, 
* llamar a la carga de escenas, ejecutar el bucle principal, y posteriormente
* liberar la dll del juego y los modulos
*/
class EngineCore {

public:

	//constructor y destructor vacios ya que todo se gestiona con otros metodos
	EngineCore() {};
	~EngineCore() {};

	/**
	* @brief Inicializa el motor, con la configuracion inicial y sus modulos
	*/
	void initEngine();

	/**
	* @brief Carga la dll del juego y la primera escena
	*/
	void loadGame();

	/**
	* @brief Ejecuta el bucle principal de juego
	*/
	void runEngine();

	/**
	* @brief Libera la factoria de componentes y la dll del juego
	*/
	void freeGame();

	/**
	* @brief Libera todos los modulos del motor
	*/
	void freeEngine();


private:

	//inicializa los modulos
	void initModules();

	//creacion del singleton de ComponentFactory
	void initComponentFactory();

	//registra los modulos del motor a la factoria
	void registerEngineComponents();

	//cargar la configuracion del fichero .cfg (nombre dllJuego, escena inicial...)
	void loadConfig();

	//cargar la dll del juego explicitamente y registrar sus componentes
	void loadDll();

	void loadFirstScene();

	void runMainLoop();

	//debe hacerse antes de liberar la dll del juego
	void freeComponentFactory();

	void freeDll();

	void freeModules();

	void loadScene(std::string sceneName);


	void handleEvents();
	void update();
	void fixedUpdate();
	void render();

	void refresh();

	//nombre de archivo de configuracion NO cambiar
	const char* CONFIG_FILE = "vdk_engine.cfg";

	//mapa string/string, con gestion muy sencilla para leer informacion del archivo de 
	//configuracion del motor
	std::unordered_map<std::string, std::string> _configData;

	vdk_input::InputManager _input;

	vdk_EC::ComponentFactory* _componentFactory = nullptr;

	//referencia a la dll del juego
	HMODULE _hModule = nullptr;

	//escenas activas
	std::vector<vdk_EC::Scene> _scenes;

	//escenas que deben ser cargadas o descargadas
	std::vector<std::string> _toUnloadScenes;
	std::vector<std::string> _toLoadScenes;

	bool _running = false;

	double _deltaTime;

	const int FIXED_UPDATE_FRAME_RATE = 60;
	const double FIXED_DELTA_TIME = 1.f/FIXED_UPDATE_FRAME_RATE;
	const int MAX_FIXED_UPDATE_PER_FRAME = 5;
};



}



#endif // !ENGINE_CORE_H