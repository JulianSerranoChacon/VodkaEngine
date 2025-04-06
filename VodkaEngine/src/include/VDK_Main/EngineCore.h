#pragma once
#ifndef ENGINE_CORE_H
#define ENGINE_CORE_H


#include "VDK_Input/InputManager.h"
#include "VDK_Physics/PhysicsMain.h"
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
#include <VDK_Utils/checkML.h>



namespace vdk_scene_loader {

class SceneCreator;

}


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



#pragma region Carga y descarga de escenas

	/**
	* @brief carga la escena en memoria, sin activarla ni lanzarla a ejecucion
	* 
	* Para cargar la escena, lee del fichero de escena, y crea la memoria necesaria, llama el initSerializedFields
	* pero no llama a ninguna funcion (awake/start/onEnable) de los componentes
	* 
	* Solo carga la escena si la escena no esta ya cargada, en cualquier otro caso, no hace nada
	* 
	* Ocurre en el mismo instante en el que se llama
	*/
	void loadScene(std::string sceneName);

	/**
	* @brief activa una escena, agregandola al bucle principal de ejecucion
	* 
	* Si la escena ya estaba activa, no hace nada
	* 
	* Si la escena ya estaba cargada en memoria, y useLoaded esta activo, se usara la escena cargada directamente 
	* y la escena dejara de figurar como que esta cargada (se evita leer del fichero de escena y copiar memoria)
	* 
	* Si la escena ya estaba cargada en memoria, y useLoaded no esta activo, se hara una copia de la escena cargada
	* y sera la copia la que se lance a ejecucion, la escena seguira figurando como cargada (se evita leer del ficheor de escena)
	* 
	* Si la escena no estaba cargada en memoria, se ignora useLoaded, y se carga y activa la escena , leyendo del fichero de escena
	* y creando la memoria correspondiente. La escena no figurara como cargada. 
	* 
	* En el instante en el que se llama se llama a todos los awake, start y onEnable (si corresponde), de todos los 
	* componentes de la escena (misma filosofia que al ejecutar Instantatie), sin embargo la ejecucion del update
	* comenzara en el frame siguiente (misma filosifia que con instantiate)
	*/
	void activeScene(std::string sceneName, bool useLoaded = false);



	/**
	* @brief descarga la escena de memoria 
	* 
	* Si la escena no estaba cargada no hace nada, independientemenente de si este activa o no
	* Ocurre en el instante en el que se llama
	*/
	void unloadScene(std::string sceneName);



	/**
	* @brief desactiva y elimina la escena indicada
	* 
	* Si la escena figuraba como cargada, no la descarga, solo se encarga de la escena que estaba ejecutandose
	* Tanto la desactivacion como la destruccion ocurren al final del frame
	*/
	void desactiveScene(std::string sceneName);


#pragma endregion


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

	void updatePhysicsComponentsInScene(vdk_EC::Scene* scene);

	void renderScene(vdk_EC::Scene* scene);
	void renderUIScene(vdk_EC::Scene* scene);

	//REFRESH

	void addComponentsInScene(vdk_EC::Scene* scene);
	void deleteComponentsInScene(vdk_EC::Scene* scene);
	void changeComponentsEnableStateInScene(vdk_EC::Scene* scene);



#pragma endregion



	void changeScenes();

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

	/*
	Explicacion gestion de escenas

	Tenemos 2 listas de escenas, las que estan cargadas en memoria y las que estan activas en ejecucion
	
	Las escenas cargadas, son escenas que han creado ya todos los GameObject y Component, pero que todavia no estan ejecutandose
	Las escenas activas son las que se estan ejecutando en el bucle principal del juego

	Las escenas cargadas sirven para evitar tener que leer de fichero cada vez que se activa una escena, se pueden usar como una 
	plantilla de la cual copiar todos sus objetos y componentes para crear escenas mas rapido. Tambien se puede evitar esta copia
	al activar la escena, pero si se hace, cuandos se vuelva a necesitar dicha escena, se tendra que volver a leer del fichero de escena
	
	*/


	//escenas activas
	std::unordered_map<std::string,vdk_EC::Scene*> _activeScenes;
	
	//escenas cargadas en memoria , listas para activar en cualquier momento
	std::unordered_map<std::string,vdk_EC::Scene*> _loadedScenes;

	//lista de scene creators para las escenas cargadas
	std::unordered_map<std::string,vdk_scene_loader::SceneCreator*> _scenesCreators;

	//nombres de escenas que deben ser activadas o desactivadas
	//set para evitar repeticiones
	//solo guardamos el puntero a scene porque la escenas ya tienen el nombre
	std::set<vdk_EC::Scene*> _toDesactiveScenes;
	std::set<vdk_EC::Scene*> _toActiveScenes;



	//GESTION DEL BUCLE PRINCIPAL

	bool _running = false;
	
	//variable de la clase porque probablemente luego se tenga que acceder a ella, clase Time?
	double _deltaTime = 0;

	//constantes del fixedUpdate
	const int FIXED_UPDATE_FRAME_RATE = 60;
	const double FIXED_DELTA_TIME = 1.f/FIXED_UPDATE_FRAME_RATE;
	const int MAX_FIXED_UPDATE_PER_FRAME = 5;


	// modulos 
	vdk_render::RenderManager *_renderManager;
#pragma endregion

};

/*
GESTION DE ESCENAS

-activeScenes
-loadedScenes


//solo desactiva si esta activa
desactiveScene(string name){

if(activeScene(name)){



}
else //nada


}

//solo descarga si esta cargada
unloadScene(name){

if(loadedScenes(name)){


}
else //nada

}


//añade a la lista de cargadas
loadScene(){

if(!loadedScenes()){



}
else //nada

}

//activa si esta cargada, si ademas useLoaded, usa la "original" sino copia
activeScene(bool useLoaded){

if(!actived){

if(loadedScene(scene)){

if(useLoaded) reutilizar la loaded
else copiarla

}


}


}

bool isActive(scene) tener en cuenta las encoladas?
bool isLoaded(scene) tener en cuenta las encoladas?

momento de creacion y flush de las cosas


load y unload pueden ser instantaneas
active, debe ser instantanea ya que esperas poder acceder a la escena, y se ejecutan init,awake y start
desactive, no puede ser instantanea ya que estamos recorriendo la escena, se debe hacer el flush al final 


}



*/


}



#endif // !ENGINE_CORE_H