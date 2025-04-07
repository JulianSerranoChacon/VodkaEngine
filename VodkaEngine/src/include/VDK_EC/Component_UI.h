#pragma once
#ifndef COMPONENT_UI_H
#define COMPONENT_UI_H

#include "Component.h"


namespace vdk_EC {

/**
* @class Component_UI
* @brief clase para los componentes de la UI
* 
* Todos los componentes de la UI deben heredar de esta clase, que garantiza que tengan una layer y metodos para gestonarla
* 
*/
VDK_API class Component_UI : public Component {

public:

	/**
	* @brief devuelve la layer a la que pertenece este componente
	*/
	inline virtual ui_layer_t getLayer() const final {
		return _uiLayer; 
	}

	/**
	* @brief cambia la layer del componente a la que se le indica por parametro
	* @param newLayer nueva layer del componente 
	*/
	inline void changeLayer(ui_layer_t newLayer);

protected:
	
	ui_layer_t _uiLayer;
};




}



#endif // !COMPONENT_UI_H
