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
#include "VDK_Window/Window.h"
//Test del wrapper de window

int main(int argc, char **argv)
{

    vdk_input::InputManager input;
    //vdk_EC::helloEC();



    std::cout << "Hello world from main module (executable)!!!" << '\n';

    vdk_EC::helloEC();

    vdk_render::RenderManager* render;
    render = vdk_render::RenderManager::getInstance();
    render->initRender(); //inicializamos reneder
    render->setUpMockScene();    //solo para q se vea alguna escena
    vdk_render::helloRender();
    vdk_UI::helloUI();

    /*
    vdk_physics::helloPhysics();

    vdk_sound::helloSound();

    vdk_scripting::helloScripting();

    vdk_scene_loader::helloSceneLoader();
    */

    
    input.init(render->getWindow());
    
    
    auto lastTime = std::chrono::high_resolution_clock::now();
    std::ifstream file("Assets/fichero.txt");
    while(!input.getQuit())
    {
        auto currentTime = std::chrono::high_resolution_clock::now();
        double deltaTime = (currentTime - lastTime).count();
        // convertimos el tiempo de microsegudnos a segundos
        deltaTime = deltaTime / 1000000000.0f;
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