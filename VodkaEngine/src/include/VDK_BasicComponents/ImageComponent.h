#pragma once
#ifndef UI_IMAGE_WRAPPER_H
#define UI_IMAGE_WRAPPER_H

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "VDK_EC/Component.h"


namespace vdk_basic_components
{
	VDK_API class ImageComponent : public vdk_EC::Component {
	public:
		ImageComponent();

		virtual Component* clone() const override {
			return new ImageComponent(*this);
		}

		void awake() override;

		void start() override;
		
		void update() override;

		void onEnable() override;

		void onDisable() override;

		void onDestroy() override;

		void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map) override;
	private:


	};
}
#endif