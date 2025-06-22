#pragma once
#ifndef ENGINE_CORE_H
#define ENGINE_CORE_H

//includes de tads necesarios
#include <string>
#include <unordered_map>
#include <map>
#include <optional>


//para la dll del juego
#include <Windows.h>

//definiciones como uid_t
#include "VDK_EC/Defs.h"
#include <unordered_set>


//#include <VDK_Utils/checkML.h>


namespace vdk_scene_loader {

	class SceneCreator;
}

namespace vdk_render {

	class RenderManager;
}

namespace vdk_main {

	class EngineLauncher;
}

namespace vdk_EC {

	class ComponentFactory;
	class Scene;
	class GameObject;
	class Component;
}



namespace vdk_core {


class Time;
class SceneManager;

/**
* @class EngineCore
* @brief Clase que se encarga del manejo principal del motor
* 
* Se encarga de inicializar los modulos del motor, cargar la dll del juego, 
* llamar a la carga de escenas, ejecutar el bucle principal, y posteriormente
* liberar la dll del juego y los modulos
*/
class EngineCore {

	//toda la clase es privada para evitar que el usuario tenga acceso a sus metodos
private:

	//constructor y destructor vacios ya que todo se gestiona con otros metodos
	EngineCore() {};
	~EngineCore() {};

	//no son publicos pero son los unicos pensados para llamarse desde fuera
#pragma region Metodos publicos 

	/**
	* @brief Inicializa el motor, con la configuracion inicial y sus modulos
	*/
	VDK_API void initEngine();

	/**
	* @brief Carga la dll del juego y la primera escena
	*/
	VDK_API void loadGame();

	/**
	* @brief Ejecuta el bucle principal de juego
	*/
	VDK_API void runEngine();

	/**
	* @brief Libera la factoria de componentes y la dll del juego
	*/
	VDK_API void freeGame();

	/**
	* @brief Libera todos los modulos del motor
	*/
	VDK_API void freeEngine();

#pragma endregion



	//inicializa los modulos
	void initModules();

	//creacion del singleton de ComponentFactory
	void initComponentFactory();

	//registra los modulos del motor a la factoria
	void registerEngineComponents();

	//quita el registro de los modulos del motor a la factoria
	void unregisterEngineComponents();

	//quita el registro de los modulos del proyecto a la factoria
	void unregisterProjectComponents();

	//cargar la configuracion del fichero .cfg (nombre dllJuego, escena inicial...)
	void loadConfig();

	//cargar la dll del juego explicitamente y registrar sus componentes
	void loadDll();

	void loadFirstScene();

	void runMainLoop();

	//debe hacerse antes de liberar la dll del juego
	void freeComponentFactory();

	VDK_API void freeDll();

	void freeModules();

	void freeScenes();



#pragma region Carga y descarga de escenas

	
	VDK_API void loadScene(const std::string& sceneName);

	VDK_API void activeScene(const std::string& sceneName, bool useLoaded = false);



	VDK_API void unloadScene(const std::string& sceneName);

	VDK_API void desactiveScene(const std::string& sceneName);


	VDK_API void restartScene(const std::string& sceneName);


#pragma endregion


#pragma region Cambio de objetos entre escenas


	void changeGameObjectScene(vdk_EC::GameObject* gameObject, const std::optional<std::string>& newSceneName = std::nullopt);

	void setPersistent(vdk_EC::GameObject* gameObject);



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


	void renderScene(vdk_EC::Scene* scene);
	void renderUIScene(vdk_EC::Scene* scene);

	//REFRESH

	void deleteGameObjectsInScene(vdk_EC::Scene* scene);

	void addComponentsInScene(vdk_EC::Scene* scene);
	void deleteComponentsInScene(vdk_EC::Scene* scene);
	void changeComponentsEnableStateInScene(vdk_EC::Scene* scene);


	//GESTION DE FISICAS

	void updatePhysicsComponentsInScene(vdk_EC::Scene* scene);


	void updatePositionsBeforeFixedUpdate();

	void updatePositionsAfterFixedUpdate();

	void updatePositionsBeforeFixedUpdateInScene(vdk_EC::Scene* scene);

	void updatePositionsAfterFixedUpdateInScene(vdk_EC::Scene* scene);


	void pollPhysicsEvents();

	//METODOS AUXILIARES

	//para saber si un componente esta activo y el gameObject que lo contiene esta vivo
	//se usa para evitar hacer update,render,fixedUpdate, de objetos que hayan sido destruidos o desactivados este frame
	bool isComponentEnabledAndAlive(vdk_EC::Component* component);

#pragma endregion



	void refreshDeleteGameObjects();

	void refreshAddComponents();

	void refreshDeleteComponents();

	void refreshChangeEnableState();

	void refreshChangeSceneObjects();

	void refreshDeleteScenes();

	void refreshLoadScenes();
	void refreshAddScenes();	

	void refreshRestartScenes();







	//INICIALIZACION DE ESCENAS

	//estos metodos se deben llamar solo despues de cargar la escena,
	// asumen que todos los componentes estan en las listas de enabled y disabled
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


	//escena que no es destruida hasta el cierre de la aplicacion
	vdk_EC::Scene* _persistentScene = nullptr;

	//escenas activas
	std::unordered_map<std::string,vdk_EC::Scene*> _activeScenes;
	
	//escenas cargadas en memoria , listas para activar en cualquier momento
	std::unordered_map<std::string,vdk_EC::Scene*> _loadedScenes;



	//nombres de escenas que deben ser activadas , desactivadas o reiniciadas
	//map para evitar repeticiones, map : sceneName -> Scene*
	//solo guardamos el puntero a scene porque la escenas ya tienen el nombre
	std::map<std::string, vdk_EC::Scene*> _toDesactiveScenes;
	std::map<std::string, vdk_EC::Scene*> _toRestartScenes;
	//nombres de escenas que deben ser cargadas al final del frame
	std::unordered_set<std::string> _toLoadScenes;



	//lista de objetos que van a ser cambiados de escena
	// _uid(GameObject) -> originalSceneName/newSceneName (nombres optional, std::nullopt significa que es _persistentScene)
	std::unordered_map<vdk_EC::uid_t,std::pair<std::optional<std::string>, std::optional<std::string>>> _toChangeSceneObjects;
	//la mayoría de escenas no estan cargadas.
	std::map<std::string, bool> _toActiveScenes;
	
	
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
	vdk_core::SceneManager* _sceneManager = nullptr;
#pragma endregion


	//CLASES FRIEND

	//el scene manager llama a los metodos de gestion de escenas del EngineCore
	friend SceneManager;

	//el engineLauncher se encarga de crear y lanzar el EngineCore
	friend vdk_main::EngineLauncher;

}; // end EngineCore


}



#endif // !ENGINE_CORE_H