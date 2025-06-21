#include "EngineLauncher.h"


#include "VDK_Core/EngineCore.h"

#include "VDK_Debug/DebugMain.h"
#include "VDK_Utils/VdkException.h"
#include <SDL_messagebox.h>

//Si estamos en release, escondemos la consola y usamos el entry point de Windows
#ifdef NDEBUG
#pragma comment(linker, "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup")
#else
//Si estamos en debug, mostramos la consola y usamos el entry point de consola
#pragma comment(linker, "/SUBSYSTEM:CONSOLE")
#endif

namespace vdk_main {


	void EngineLauncher::launchEngine()
	{
        vdk_core::EngineCore engineCore;

        try
        {



            engineCore.initEngine();
            vdk_debug::log(vdk_debug::getLoc(), "Engine Inicializado");

            engineCore.loadGame();
            vdk_debug::log(vdk_debug::getLoc(), "Juego Cargado");

            engineCore.runEngine();

            engineCore.freeGame();

            engineCore.freeEngine();

        }
        catch (vdk_Utils::FatalVdkError f)
        {
            vdk_debug::error(std::string(f.what()), f.getLocation());

            std::string msg = std::string(f.getLocation().file_name()) +
                " (" +
                std::to_string(f.getLocation().line()) + ") " + f.what();

            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "ERROR", msg.c_str(), nullptr);

            //si no hemos liberado la dll del juego ()
            if (engineCore._hModule != nullptr) {
                engineCore.freeDll();
            }
        }
	}

}