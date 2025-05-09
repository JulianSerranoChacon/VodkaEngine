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
	VDK_API class Time {


	public:
		VDK_API static Time* getInstance();

		VDK_API static void init();

		VDK_API static void close();



		/**
		* @brief devuelve el delta time del frame actual, teniendo en cuenta el timeScale
		*/
		VDK_API double getDeltaTime();

		/**
		* @brief devuelve el fixed delta time del frame actual, teniendo en cuenta el timeScale
		*/
		VDK_API double getFixedDeltaTime();




		/**
		* @brief establece el timeScale, scale debe ser un valor positivo o 0
		*/
		VDK_API void setTimeScale(double scale);

		/**
		* @brief devuelve el timeScale
		*/
		VDK_API double getTimeScale();



		/**
		* @brief devuelve el verdadero delta time del frame actual, sin tener en cuenta el deltaTime
		*/
		VDK_API double getRealDeltaTime();

		/**
		* @brief devuelve el verdadero fixed delta time del frame actual, sin tener en cuenta el deltaTime
		*/
		VDK_API double getRealFixedDeltaTime();

	private:

		//solo lo llama el EngineCore
		VDK_API void setDeltaTime(double t);

		//solo lo llama el EngineCore
		VDK_API void setFixedDeltaTime(double t);

		


		static double _deltaTime;

		static double _fixedDeltaTime;

		static double _timeScale;

		//TODO: timeScale, realDeltaTime...
		static Time* _instance;

		//para que el bucle principal asigne el deltaTime cada frame
		friend vdk_core::EngineCore;
	};
}

#endif // !TIME_H