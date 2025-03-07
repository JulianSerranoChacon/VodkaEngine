#pragma once
#ifndef ENGINE_CORE_H
#define ENGINE_CORE_H


#include "VDK_Input/InputManager.h"
#include "VDK_Physics/PhysicsMain.h"
#include "VDK_Render/RenderMain.h"
#include"VDK_Render/RenderManager.h"
#include "VDK_Scripting/ScriptingMain.h"
#include "VDK_Sound/SoundMain.h"
#include "VDK_UI/UI_Main.h"
#include "VDK_SceneLoader/SceneLoaderMain.h"
#include "VDK_EC/EC_Main.h"



//Test del wrapper de window
#include "VDK_Render/Window.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>

#include <Windows.h>

#include <VDK_EC/ComponentFactory.h>
#include <VDK_EC/Scene.h>


namespace vdk_main {

	
class EngineCore {

	//inicializa los modulos
	void initModules();

	void initComponentFactory();

	//registra los modulos del motor a la factoria
	void registerEngineComponents();

	//cargar la configuracion del fichero .cfg (nombre dllJuego, escena inicial...)
	void loadConfig();

	//cargar la dll del juego explicitamente y registrar sus componentes
	void loadDll();

	void loadFirstScene();

	void runMainLoop();

	//debe hacerse antes de liberar la dll del juego
	void freeComponentFactory();

	void freeDll();

	void freeModules();

	void loadScene(std::string sceneName);

	
private:
	//config data
	std::unordered_map<std::string, std::string> configData;



	vdk_input::InputManager input;

	vdk_EC::ComponentFactory* componentFactory;

	HMODULE hModule;




	std::vector<vdk_EC::Scene> scenes;
	std::vector<std::string> toUnloadScenes;
	std::vector<std::string> toLoadScenes;

};



}



#endif // !ENGINE_CORE_H