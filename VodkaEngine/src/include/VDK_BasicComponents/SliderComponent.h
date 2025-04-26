#pragma once
#ifndef UI_SLIDER
#define UI_SLIDER

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "VDK_EC/Component.h"
//#include "../VDK_UI/UIManager.h"
//#include "../VDK_UI/VDK_Slider.h"

namespace vdk_UI {
	class VDK_Slider;
	class UIManager;
}



namespace vdk_basic_components
{
	VDK_API class SliderComponent : public vdk_EC::Component {
	public:
		SliderComponent() = default;

		SliderComponent(const SliderComponent& other);

		virtual Component* clone() const override {
			return new SliderComponent(*this);
		}

		void changePos(float x, float y);
		
		void changeSize(float width, float height);

		void changeMaterial(std::string mat);

		void changeMaterialFront(std::string mat);

		void setMinValue(float min);

		void setMaxValue(float max);
		
		void setValue(float val);


		void awake() override;

		//void start() override;
		
		void update() override;

		//void onEnable() override;

		//void onDisable() override;

		//void onDestroy() override;

		void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map) override;
	private:
		//De 0 a 1
		float _posX;
		float _posY;
		float _width;
		float _height;

		float _maxValue = 1.0f;
		float _minValue = 0.0f;
		float _value = 0.5f;

		std::string _name;		

		std::string _material;
		std::string _materialFront;

		vdk_UI::UIManager* _uiManager;
		vdk_UI::VDK_Slider* _slider;

	};
}
#endif