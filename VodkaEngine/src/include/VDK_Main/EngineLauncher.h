#pragma once
#ifndef ENGINE_LAUNCHER_H
#define ENGINE_LAUNCHER_H



namespace vdk_main {



/*
* @class EngineLauncher
* @brief Se encarga de lanzar la ejecucion del motor
* 
* Es una clase auxiliar	que se encarga de ocultar la clase EngineCore para que el usuario no la pueda usar,
* solo crea el EngineCore y llama a los metodos del motor, no es exportada para que el usuario tampoco
* tenga acceso a esta clase
* 
* Esta es la unica clase que deberia estar en el modulo VDK_Main, ya que este modulo no puede exportar nada
*/
class EngineLauncher {

public:

	EngineLauncher() {};
	~EngineLauncher() {};

	/*
	* @brief lanza la ejecucion del motor 
	*/
	void launchEngine();
};


}







#endif // !ENGINE_LAUNCHER_H

