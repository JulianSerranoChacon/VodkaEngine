#pragma once
#ifndef UI_IMAGE
#define UI_IMAGE

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "VDK_EC/Component.h"
//#include "../VDK_UI/UIManager.h"
//#include "../VDK_UI/VDK_Panel.h"

namespace vdk_UI {
	class VDK_Panel;
	class UIManager;
}

namespace vdk_basic_components
{
	VDK_API class ImageComponent : public vdk_EC::Component {
	public:
		ImageComponent() = default;

		ImageComponent(const ImageComponent& other);

		VDK_API virtual Component* clone() const override {
			return new ImageComponent(*this);
		}

		/**
		 * @brief Metodo para cambiar la posicion de la imagen
		 * @param x Posicion en el eje x
		 * @param y Posicion en el eje y		
		 */
		VDK_API void changePos(float x, float y);
		
		/**		 
		 * @brief Metodo para cambiar el tamaño de una imagen
		 * @param width Ancho
		 * @param height Alto
		 */
		VDK_API void changeSize(float width, float height);

		/**
		 * @brief Metodo para cambiar el material de la imagen
		 * @param mat Nombre del material
		 */
		VDK_API void changeMaterial(std::string mat);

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

		std::string _name;

		std::string _material;

		vdk_UI::UIManager* _uiManager;
		vdk_UI::VDK_Panel* _panel;
	};
}
#endif