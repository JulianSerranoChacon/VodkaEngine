#pragma once
#ifndef UI_BUTTON
#define UI_BUTTON

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "VDK_EC/Component.h"
#include <functional>
#include <list>
//#include "../VDK_UI/UIManager.h"
//#include "../VDK_UI/VDK_Button.h

#include "../VDK_Input/Action.h"
#include "../VDK_Input/InputManager.h"

using CallbackClickeable = std::function<void(void)>;

namespace vdk_UI {
	class VDK_Button;
	class UIManager;
}

namespace vdk_basic_components
{
	VDK_API class ButtonComponent : public vdk_EC::Component {
	public:
		ButtonComponent() = default;

		ButtonComponent(const ButtonComponent& other);

		VDK_API virtual Component* clone() const override {
			return new ButtonComponent(*this);
		}

		/**
		* @brief Metodo para cambiar la posicion de un boton
		* @param x Posicion en el eje x
		* @param y Posicion en el eje y
		*/
		VDK_API void changePos(float x, float y);
		
		/**
		* @brief Metodo para cambiar el tamaño de un boton
		* @param width Ancho
		* @param height Alto
		*/
		VDK_API void changeSize(float width, float height);

		/**
		* @brief Metodo para cambiar el material renderizado como boton
		* @param mat Nombre del material
		*/
		VDK_API void changeMaterial(std::string mat);

		/**
		* @brief Metodo para cambiar el texto renderizado por el label del boton
		* @param txt 
		*/
		VDK_API void changeText(std::string txt);
		
		/**
		* @brief Metodo para cambiar la fuente de las letras del texto del boton
		* @param font Nombre de la fuente
		*/
		VDK_API void setFont(std::string font);

		/**
		* @brief Registra un callback dentro del boton
		* @param callback Callback a registrar
		* @return retorna un iterador al callback de dentro de la lista del boton
		*/
		VDK_API std::list<CallbackClickeable>::iterator registerOnClickEnterCallback(const CallbackClickeable& callback);


		/**
		* @brief Desregistra un callback del boton.
		* @param callbackIt Iterador que apunta a la posición del callback en la lista del boton.
		* @return
		*/		
		VDK_API void deRegisterOnClickEnterCallback(std::list<CallbackClickeable>::iterator callbackIt);


		/**
		* @brief Registra un callback dentro del boton
		* @param callback Callback a registrar
		* @return retorna un iterador al callback de dentro de la lista del boton
		*/
		VDK_API std::list<CallbackClickeable>::iterator registerOnClickExitCallback(const CallbackClickeable& callback);

		/**
		* @brief Desregistra un callback del boton.
		* @param callbackIt Iterador que apunta a la posición del callback en la lista del boton.
		* @return
		*/
		VDK_API void deRegisterOnClickExitCallback(std::list<CallbackClickeable>::iterator callbackIt);

		/**
		 * @brief Retorna si el raton esta clicando encima del boton
		 * @return True si el raton está encima y clicando, false si no
		 */
		VDK_API bool getIsPressed() { return _isPressed; };

		/**
		 * @brief Retorna si el raton esta encima del boton
		 * @return True si el raton está encima, false si no
		 */
		VDK_API bool getIsHover() { return _isHover; };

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

		std::string _text;
		std::string _font;
		std::string _material;

		vdk_UI::UIManager* _uiManager;
		vdk_UI::VDK_Button* _button;

		bool _isPressed = false;
		bool _isHover = false;

		bool isMouseInBox(const vdk_input::Action::ActionContext& context);

		void inputLogic(const vdk_input::Action::ActionContext& context);
	};
}
#endif