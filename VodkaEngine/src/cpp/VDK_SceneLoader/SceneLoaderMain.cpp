#include "SceneLoaderMain.h"

#include <iostream>
#include <string>
#include <filesystem>

#include "lua.hpp"
#include "LuaBridge.h"

#include "SerializerLua.h"
#include "SceneCreator.h"
#include "VDK_EC/SerializedObject.h"
#include "VDK_EC/Scene.h"

namespace vdk_scene_loader {


	void helloSceneLoader() {

		std::cout << "Hello from sceneLoader module !!!" << '\n';

		

		//ATENCION, LA RUTA RELATIVA NO FUNCIONA QUIZA DEBIDO A LAS RUTAS DEL VINCULADOR, PARA TESTEAR ESCRIBIR LA RUTA ABSOLUTA
		vdk_EC::Scene* scene = new vdk_EC::Scene();

		SceneCreator sc = SceneCreator("C:/Users/adria/OneDrive/Documentos/GitHub/2425-Grupo03-VodkaEngine/VodkaEngine/build/assets/scenes/SceneTest.lua", scene);


		//No borrar
		//float p = std::get<float>(var);

	}

}
