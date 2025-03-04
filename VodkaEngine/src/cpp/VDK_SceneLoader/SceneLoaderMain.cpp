#include "SceneLoaderMain.h"

#include <iostream>
#include <string>
#include "lua.hpp"
#include "LuaBridge.h"

#include "SerializerLua.h"
#include "../VDK_EC/SerializedObject.h"

namespace vdk_scene_loader {


	void helloSceneLoader() {

		std::cout << "Hello from sceneLoader module !!!" << '\n';

		SerializerLua myScene = SerializerLua();

		SceneData data = myScene.loadScene("../../build/assets/scenes/SceneTest.lua");

		vdk_EC::SerializedObject::BasicTypes var = data.entities[0].components[0].initVariables["velocity"].getBasicValue().value();

		float p = std::get<float>(var);

		//std::cout << ;
	}

}
