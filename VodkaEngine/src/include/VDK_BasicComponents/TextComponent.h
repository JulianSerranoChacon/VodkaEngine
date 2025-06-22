#pragma once
#ifndef UI_TEXT
#define UI_TEXT

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "VDK_EC/Component.h"

namespace vdk_UI {
	class VDK_Label;
	class VDK_Panel;
	class UIManager;
}

namespace vdk_basic_components
{
	VDK_API class TextComponent : public vdk_EC::Component {
	public:
		TextComponent() = default;

		TextComponent(const TextComponent& other);

		VDK_API virtual Component* clone() const override {
			return new TextComponent(*this);
		}

		/**
		 * @brief Metodo para cambiar la posicion de un label
		 * @param x Posicion en el eje x
		 * @param y Posicion en el eje y
		 */
		VDK_API void changePos(float x, float y);
		
		/**
		 * @brief Metodo para cambiar el tamaño de un label
		 * @param width Ancho
		 * @param height Alto
		 */
		VDK_API void changeSize(float width, float height);

		/**
		 * @brief Metodo para cambiar la fuente de las letras de un label
		 * @param font Nombre de la fuente 
		 */
		VDK_API void setFont(std::string font);

		/**
		 * @brief Metodo para cambiar el texto mostrado por un label
		 * @param txt Texto a mostrar
		 */
		VDK_API void changeText(std::string txt);

		void awake() override;

		//void start() override;
		
		void update() override;

		//void onEnable() override;

		//void onDisable() override;

		void onDestroy() override;

		void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map) override;
	private:
		//De 0 a 1
		float _posX = 0;
		float _posY = 0;
		float _width = 0;
		float _height = 0;

		std::string _name;

		std::string _font;
		std::string _text;

		vdk_UI::UIManager* _uiManager = nullptr;
		vdk_UI::VDK_Label* _label = nullptr;
		vdk_UI::VDK_Panel* _panel = nullptr;
	};
}
#endif