#pragma once
#ifndef SCENE_STARTER_H
#define SCENE_STARTER_H


#include "SceneCreator.h"
#include "VDK_EC/Defs.h"

namespace vdk_EC {

	class Scene;

}

namespace vdk_scene_loader {

	/**
	 * @brief Encargada de hacer la llamada inicial necesaria a los componentes creados en la escena con anterioridad. Dichas llamadas son al awake, al start y al onEnable.
	*/
	VDK_API class SceneStarter {

	private:

		/**
		 * @brief Comnstructor vacio de la clase SceneStarter.
		*/
		SceneStarter();

		/**
		 * @brief Destructor generico de la clase SceneCreator.
		*/
		~SceneStarter();

		/**
		 * @brief Se encarga de hacer las llamadas pertinentes a los metodos de la scene para que se realice el awake, start y onEnable de todos ellos, en caso de que no haya componentes
		 * en la escena simplemente no ocurrira nada. Cabe destacar que este metodo es general, y no debera ser usado para hacer las llamadas iniciales de solo un elemento.
		 * @param scene escena cuyos componentes se quieren hacer su llamada a los metodos iniciales (awake, start y onEnable)
		 * @return 
		*/
		VDK_API void startScene(vdk_EC::Scene* scene);

	};

}

#endif