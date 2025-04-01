#pragma once
#ifndef ENGINE_CORE_H
#define ENGINE_CORE_H


#include "VDK_Input/InputManager.h"
//#include "VDK_Physics/PhysicsMain.h"
#include "VDK_Render/RenderMain.h"
#include "VDK_Render/RenderManager.h"
#include "VDK_Scripting/ScriptingMain.h"
#include "VDK_UI/UI_Main.h"
#include "VDK_SceneLoader/SceneLoaderMain.h"
#include "VDK_EC/EC_Main.h"



//Test del wrapper de window
#include "VDK_Window/Window.h"

//para leer la configuracion
#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>

//para la dll del juego
#include <Windows.h>



#include <VDK_EC/ComponentFactory.h>
#include <VDK_EC/Scene.h>
//#include <VDK_Utils/checkML.h>


namespace vdk_main {


class Time;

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

#pragma region Metodos publicos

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

#pragma endregion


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

	void freeScenes();


	void loadScene(std::string sceneName);




#pragma region Metodos bucle principal

	void handleEvents();
	void update();
	void lateUpdate();
	void fixedUpdate();
	void render();

	void refresh();

#pragma endregion

#pragma region Metodos de gestion de escenas

	//BUCLE PRINCIPAL

	void updateScene(vdk_EC::Scene* scene);
	void lateUpdateScene(vdk_EC::Scene* scene);
	void fixedUpdateScene(vdk_EC::Scene* scene);


	void renderScene(vdk_EC::Scene* scene);
	void renderUIScene(vdk_EC::Scene* scene);

	//REFRESH

	void addComponentsInScene(vdk_EC::Scene* scene);
	void deleteComponentsInScene(vdk_EC::Scene* scene);
	void changeComponentsEnableStateInScene(vdk_EC::Scene* scene);


	//GESTION DE FISICAS

	void updatePhysicsComponentsInScene(vdk_EC::Scene* scene);


	void updatePositionsBeforeFixedUpdate();

	void updatePositionsAfterFixedUpdate();


	void pollPhysicsEvents();


#pragma endregion



	void changeScenes();
	

	//INICIALIZACION DE ESCENAS

	//estos metodos se deben llamar solo despues de cargar la escena,
	// asumen que todos los componentes estan en la lista de "newComponents"
	void awakeComponentsInScene(vdk_EC::Scene* scene);
	void startComponentsInScene(vdk_EC::Scene* scene);

	//llama a enable solo si el componente esta activo, su gameObject tambien lo esta y el gameObject esta activo en la jerarquia
	void enableComponentsInScene(vdk_EC::Scene* scene);


#pragma region Variables


	//GESTION DE VARIABLES DE CONFIGURACION

	//nombre de archivo de configuracion NO cambiar
	const char* CONFIG_FILE = "vdk_engine.cfg";

	//mapa string/string, con gestion muy sencilla para leer informacion del archivo de 
	//configuracion del motor
	std::unordered_map<std::string, std::string> _configData;


	//GESTION DE MANAGERS DE MODULOS DEL MOTOR

	//puntero a la componentFactory
	vdk_EC::ComponentFactory* _componentFactory = nullptr;


	//GESTION DE LA DLL DEL JUEGO


	//referencia a la dll del juego
	HMODULE _hModule = nullptr;




	//GESTION DE ESCENAS 

	//escenas activas
	//nombre/escena
	std::unordered_map<std::string,vdk_EC::Scene*> _scenes;

	//nombres de escenas que deben ser cargadas o descargadas
	std::vector<std::string> _toUnloadScenes;
	std::vector<std::string> _toLoadScenes;



	//GESTION DEL BUCLE PRINCIPAL

	bool _running = false;
	
	//se guarda tambien en Time, para permitir al usuario acceder a ella
	double _deltaTime = 0;

	//se guarda tambien en Time, para permitir al usuario acceder a ella
	double _fixedDeltaTime = 0;

	//constantes del fixedUpdate
	const int FIXED_UPDATE_FRAME_RATE = 60;
	const double FIXED_DELTA_TIME = 1.f/FIXED_UPDATE_FRAME_RATE;
	const int MAX_FIXED_UPDATE_PER_FRAME = 5;


	// modulos 
	vdk_render::RenderManager *_renderManager = nullptr;
#pragma endregion

};



}



#endif // !ENGINE_CORE_H