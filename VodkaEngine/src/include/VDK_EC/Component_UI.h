#pragma once
#ifndef COMPONENT_UI_H
#define COMPONENT_UI_H

#include "Component.h"


namespace vdk_EC {


VDK_API class Component_UI : public Component {

public:

	inline virtual ui_layer_t getLayer() const final {
		return _uiLayer; 
	}

	inline void changeLayer(ui_layer_t newLayer);

protected:
	
	ui_layer_t _uiLayer;
};




}



#endif // !COMPONENT_UI_H
