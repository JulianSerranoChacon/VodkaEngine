#include <fstream>
#include <iostream>
#include <chrono>
#include <windows.h>
#include <SDL_messagebox.h>

#include "VDK_Input/InputManager.h"
#include "VDK_Physics/PhysicsMain.h"
#include "VDK_Render/RenderMain.h"
#include "VDK_Render/RenderManager.h"
#include "VDK_Scripting/ScriptingMain.h"
#include "VDK_Sound/SoundManager.h"
#include "VDK_UI/UI_Main.h"
#include "VDK_SceneLoader/SceneLoaderMain.h"
#include "VDK_EC/EC_Main.h"
#include "VDK_EC/ComponentFactory.h"
#include "VDK_BasicComponents/BasicComponentsMain.h"
#include "VDK_Utils/VdkException.h"
#include <string>

#include "EngineCore.h"
//#include <VDK_Utils/checkML.h>


bool useMainLoop = true;

// !TEMPORAL!: llamar a esto si se quiere hacer testeo directamente de funciones sin usar el bucle principal
void dirtyTest();

int main(int argc, char **argv)
{
    if (!useMainLoop) {
        dirtyTest();
        return 0;
    }
    
    //Dejo comentado esto del engineCore de abajo hasta que sepamos como manejarnos bien con eso,
    //despues de hacer las pruebas de funcionamiento de nuestros componentes

    //sino... usar el main loop de verdad
    vdk_main::EngineCore engineCore;
    
    try
    {

        engineCore.initEngine();
        vdk_debug::log( "Engine Inicializado" );

        engineCore.loadGame();
        vdk_debug::log( "Juego Cargado" );

        engineCore.runEngine();
        
        engineCore.freeGame();

        engineCore.freeEngine();

    } catch(vdk_Utils::FatalVdkError f)
    {
        vdk_debug::error(std::string(f.what()),f.getLocation());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"ERROR",f.what(), nullptr);
        return -1;
    }

    //while (true); //esto es solo para debug
   
    return 0;
}




//de momento tiene lo que tenia antes el main, editar a gusto
void dirtyTest()
{
   
}
