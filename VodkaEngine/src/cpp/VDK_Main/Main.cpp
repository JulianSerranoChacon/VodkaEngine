#include <fstream>
#include <iostream>
#include <chrono>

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

#include "EngineCore.h"
#include <VDK_Utils/checkML.h>


bool useMainLoop = true;

// !TEMPORAL!: llamar a esto si se quiere hacer testeo directamente de funciones sin usar el bucle principal
void dirtyTest();

int main(int argc, char **argv)
{
    if (!useMainLoop) {
        dirtyTest();
        return 0;
    }

    //sino... usar el main loop de verdad
    vdk_main::EngineCore engineCore;
    
    engineCore.initEngine();

    engineCore.loadGame();

    //Llamada a helloUI para hacer pruebas sobre Overlay
    vdk_UI::helloUI();
    
    
    engineCore.runEngine();

    engineCore.freeGame();

    engineCore.freeEngine();
    return 0;
}




//de momento tiene lo que tenia antes el main, editar a gusto
void dirtyTest()
{
   
}
