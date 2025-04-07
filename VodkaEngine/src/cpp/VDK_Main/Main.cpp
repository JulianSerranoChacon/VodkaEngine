#include <fstream>
#include <iostream>
#include <chrono>

#include "VDK_Input/InputManager.h"
#include "VDK_Physics/PhysicsMain.h"
#include "VDK_Render/RenderMain.h"
#include "VDK_Render/RenderManager.h"
#include "VDK_Scripting/ScriptingMain.h"
#include "VDK_Sound/SoundManager.h"
#include "VDK_SceneLoader/SceneLoaderMain.h"
#include "VDK_EC/EC_Main.h"
#include "VDK_EC/ComponentFactory.h"
#include "VDK_BasicComponents/BasicComponentsMain.h"
#include "VDK_Utils/VdkException.h"
#include <string>

#include "EngineCore.h"
//#include <VDK_Utils/checkML.h>


int main(int argc, char** argv)
{

	//Dejo comentado esto del engineCore de abajo hasta que sepamos como manejarnos bien con eso,
	//despues de hacer las pruebas de funcionamiento de nuestros componentes
	try {
		//sino... usar el main loop de verdad
		vdk_main::EngineCore engineCore;

		engineCore.initEngine();

		engineCore.loadGame();

		engineCore.runEngine();

		engineCore.freeGame();

		engineCore.freeEngine();

	}
	catch (vdk_Utils::FatalVdkError f) {

		vdk_debug::error(std::string(f.what()) + std::string("\nEn fchero ") + f.file() +
			std::string(" line ") + std::to_string(f.line()));
		throw f;

	}


	return 0;
}

