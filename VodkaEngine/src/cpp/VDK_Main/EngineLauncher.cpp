#include "EngineLauncher.h"


#include "VDK_Core/EngineCore.h"

#include "VDK_Debug/DebugMain.h"
#include "VDK_Utils/VdkException.h"
#include <SDL_messagebox.h>

namespace vdk_main {


	void EngineLauncher::launchEngine()
	{
        vdk_core::EngineCore engineCore;

        try
        {
            engineCore.initEngine();
            vdk_debug::log("Engine Inicializado");

            engineCore.loadGame();
            vdk_debug::log("Juego Cargado");

            engineCore.runEngine();

            engineCore.freeGame();

            engineCore.freeEngine();

        }
        catch (vdk_Utils::FatalVdkError f)
        {
            vdk_debug::error(std::string(f.what()), f.getLocation());
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "ERROR", f.what(), nullptr);
        }
	}

}