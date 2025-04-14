#pragma once

#ifndef USER_COMPONENT_TEST_H
#define USER_COMPONENT_TEST_H

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "VDK_EC/Component.h"
#include <map>

namespace vdk_basic_components
{

	VDK_API class UserComponentTest : public vdk_EC::Component
	{
	public:

		void awake() override;

		void start() override;

		void update() override;

		void onDestroy() override;

		void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map) override;

		virtual Component* clone() const override {
			return new UserComponentTest(*this);
		}

	private:

		Reference<vdk_EC::GameObject>* _testReference;

		std::map<std::string, int> _mapExample;

	};

}


#endif

