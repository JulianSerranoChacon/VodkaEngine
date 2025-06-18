#pragma once

#ifndef SCENE_MANAGER_H
#define SCENE_MANAGER_H

#include "VDK_EC/Defs.h"

#include <iostream>

#include <optional>

namespace vdk_EC {

class GameObject;

}


namespace vdk_core {


class EngineCore;

/**
* @class SceneManager
* @brief clase que se encarga de proporcionar al usuario metodos para la gestion de escenas
* 
* Expone los metodos loadScene, unLoadScene, activeScene , desactiveScene y restartScene
*/
VDK_API class SceneManager {

public:
	/**
	 * @brief Devuelve la instancia del singleton, si no hay, devuelve nullptr
	 * @return Instancia de singeltone, si no hay, devuelve nullptr
	 */
	VDK_API static SceneManager* getInstance();

	
	VDK_API static void init();
#pragma region Metodos carga y descarga de escenas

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
	VDK_API static void loadScene(const std::string& sceneName);

	/**
	* @brief activa una escena, agregandola al bucle principal de ejecucion
	* 
	* Solo se activa la escena, si no estaba activada (ejecutando su update) previamente , no tiene en cuenta escenas que vayan a ser desactivadas 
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
	VDK_API static void activeScene(const std::string& sceneName);


	/**
	* @brief descarga la escena de memoria
	*
	* Si la escena no estaba cargada no hace nada, independientemenente de si este activa o no
	* Ocurre en el instante en el que se llama
	*/
	VDK_API static void unloadScene(const std::string& sceneName);

	/**
	* @brief si la escena estaba activa, la desactiva y la elimina
	*
	* Solo desactiva la escena, si estaba activada (ejecutando su update) previamente y no estaba marcada para ser reiniciada, no tiene en cuenta escenas que vayan a ser activadas
	* 
	* Si la escena figuraba como cargada, no la descarga, solo se encarga de la escena que estaba ejecutandose
	* Tanto la desactivacion como la destruccion ocurren al final del frame
	*/
	VDK_API static void desactiveScene(const std::string& sceneName);


	/**
	* @brief si la escena estaba activa, la desactiva y vuelve a cargarla 
	* 
	* Solo reinicia la escena si la escena estaba activa (ejecutando su update) y no estaba marcada para ser desactivada
	* 
	* La desactivacion y eliminacion de la escena, asi como la creacion de la nueva escena ocurren al final del frame
	*/
	VDK_API static void restartScene(const std::string& sceneName);


#pragma endregion


#pragma region Metodos de cambio de objetos entre escenas

	/**
	* @brief cambia el objeto a la escena indicada
	* 
	* Si la escena indicada no esta activa, no hace nada
	* Si la escena indicada va a ser desactivada o reiniciada, el objeto se destruira con la escena
	* 
	* El cambio sucede al final del frame
	*/
	VDK_API static void changeGameObjectScene(vdk_EC::GameObject* gameObject, const std::optional<std::string>& newSceneName = std::nullopt);


	/**
	* @brief cambia el objeto a la escena _persistentScene
	* 
	* El cambio sucede al final del frame
	*/
	VDK_API static void setPersistent(vdk_EC::GameObject* gameObject);


#pragma endregion


private:

	static SceneManager* _instance;

	static void setEngineCore(EngineCore* engineCore);
	
	static EngineCore* _engineCore;

	//para que pueda settear la instancia
	friend EngineCore;
};



}

#endif // !SCENE_MANAGER_H
