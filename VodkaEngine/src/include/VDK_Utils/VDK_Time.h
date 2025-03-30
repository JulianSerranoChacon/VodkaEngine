#pragma once
#ifndef VDK_TIME_H //IMPORTANTE, CAMBIADO PARA NO DAR CONFLICTOS CON TIME.H DE CTIME
#define VDK_TIME_H


namespace vdk_main
{
class EngineCore;
}
namespace vdk_Utils {





/**
* @class Time
* @brief clase que se encarga de la gestion del tiempo de la escena
*/
class Time {


public:

	/**
	* @brief devuelve el delta time de el frame actual
	*/
	inline static double getDeltaTime() {
		return _deltaTime;
	}


private:

	//solo lo llama el EngineCore
	inline static void setDeltaTime(double t) {
		_deltaTime = t;
	}


	static double _deltaTime;

	//TODO: timeScale, realDeltaTime...


	//para que el bucle principal asigne el deltaTime cada frame
	friend vdk_main::EngineCore;
};





}







#endif // !TIME_H
