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

		/**
		 * @brief Metodo para cambiar la posicion del slider
		 * @param x Posicion en el eje x
		 * @param y Posicion en el eje y		 
		 */
		VDK_API void changePos(float x, float y);
		
		/**
		 * @brief Metodo para cambiar el tamaño de un slider
		 * @param width Ancho
		 * @param height Alto
		 */
		VDK_API void changeSize(float width, float height);

		/**
		 * @brief Metodo para cambiar el material del fondo del slider
		 * @param mat Nombre del material
		 */
		VDK_API void changeMaterial(std::string mat);

		/**
		 * @brief Metodo para cambiar el material que se fillea
		 * @param mat Nombre del material
		 */
		VDK_API void changeMaterialFront(std::string mat);

		/**
		 * @brief Metodo pata setear el valor minimo del slider
		 * @param min Valor minimo del slider
		 */
		VDK_API void setMinValue(float min);

		/**
		 * @brief Metodo pata setear el valor maximo del slider
		 * @param max Valor maximo del slider
		 */
		VDK_API void setMaxValue(float max);
		
		/**
		 * @brief Metodo pata setear el valor del slider
		 * @param val Nuevo valor del slider
		 */
		VDK_API void setValue(float val);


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