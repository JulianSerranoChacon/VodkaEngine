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

#include "VDK_Utils/checkML.h"

namespace vdk_scene_loader {


	void helloSceneLoader() {

		std::cout << "Hello from sceneLoader module !!!" << '\n';

		

		//ATENCION, LA RUTA RELATIVA NO FUNCIONA QUIZA DEBIDO A LAS RUTAS DEL VINCULADOR, PARA TESTEAR ESCRIBIR LA RUTA ABSOLUTA
		vdk_EC::Scene* scene = new vdk_EC::Scene();

		const char* SCENE_PATH = "assets/scenes/SceneTest.lua";

		const char* PREFABS_PATH = "assets/prefabs/prefabsList.lua";

		SceneCreator sc = SceneCreator(SCENE_PATH, PREFABS_PATH);

		//sc.deserializeCreateAndInitialitate();
		sc.createScene();
		sc.initializeScene();


	}

}
