#include <fstream>
#include <iostream>
#include <chrono>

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

int main(int argc, char **argv)
{

    //vdk_EC::helloEC();


    vdk_input::InputManager input;

    std::cout << "Hello world from main module (executable)!!!" << '\n';

    
    input.init();

    vdk_UI::helloUI();
    

    vdk_render::RenderManager* render;
    render = vdk_render::RenderManager::getInstance();

    //TEMP: pasa la ventana al render de ogre
    render->setWindowHandle(input.getWindowHandle());

    render->initRender();    //lo inicializamos
    render->setUpMockScene();    //solo para q se vea alguna escena
    vdk_render::helloRender();

    /*
    vdk_physics::helloPhysics();

    vdk_sound::helloSound();

    vdk_scripting::helloScripting();

    vdk_scene_loader::helloSceneLoader();
    */

    vdk_EC::helloEC();

    //input.init();


    std::ifstream file("Assets/fichero.txt");

    // timer para deltaTime
    auto lastTime = std::chrono::high_resolution_clock::now();

    while(true)
    {
        auto currentTime = std::chrono::high_resolution_clock::now();
        double deltaTime = (currentTime - lastTime).count();
        // convertimos el tiempo de microsegudnos a segundos
        deltaTime = deltaTime / 1000000000;
        lastTime = currentTime; 

        input.update();
        render->renderFrame();
        render->updateRenderObjects(deltaTime);
    }

    if(file.is_open())
    {
        std::cout << "file open successfully" << '\n';

        file.close();
    } else
    {
        std::cout << "cant open file" << '\n';
    }

    input.free();
    delete render;
    return 0;
}