#pragma once
#ifndef VDK_TIME_H //IMPORTANTE, CAMBIADO PARA NO DAR CONFLICTOS CON TIME.H DE CTIME
#define VDK_TIME_H

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "VDK_Debug/DebugMain.h"

namespace vdk_core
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
	VDK_API inline static Time* getInstance() {
		return _instance;
	}

	VDK_API static void init()
	{
		if (_instance == nullptr)
		{
			vdk_debug::log("Inicializando Time...");

			_instance = new Time();
			_deltaTime = 0;
			_fixedDeltaTime = 0;

			vdk_debug::log("Time inicializado");
		}
	}

	/**
	* @brief devuelve el delta time del frame actual
	*/
	VDK_API inline static double getDeltaTime() {
		return _deltaTime;
	}

	/**
	* @brief devuelve el fixed delta time del frame actual
	*/
	VDK_API inline static double getFixedDeltaTime() {
		return _fixedDeltaTime;
	}

private:

	//solo lo llama el EngineCore
	inline static void setDeltaTime(double t) {
		_deltaTime = t;
	}

	//solo lo llama el EngineCore
	inline static void setFixedDeltaTime(double t) {
		_fixedDeltaTime = t;
	}


	static double _deltaTime;

	static double _fixedDeltaTime;

	//TODO: timeScale, realDeltaTime...
	static Time* _instance;

	//para que el bucle principal asigne el deltaTime cada frame
	friend vdk_core::EngineCore;
};





}







#endif // !TIME_H
