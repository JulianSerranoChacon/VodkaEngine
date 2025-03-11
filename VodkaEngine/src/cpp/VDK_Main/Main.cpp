#include <fstream>
#include <iostream>

#include "VDK_Input/InputManager.h"
#include "VDK_Physics/PhysicsMain.h"
#include "VDK_Physics/PhysicsManager.h"
#include "VDK_Render/RenderMain.h"
#include "VDK_Render/RenderManager.h"
#include "VDK_Scripting/ScriptingMain.h"
#include "VDK_Sound/SoundManager.h"
#include "VDK_UI/UI_Main.h"
#include "VDK_SceneLoader/SceneLoaderMain.h"
#include "VDK_EC/EC_Main.h"

//Test del wrapper de window
#include "VDK_Render/Window.h"

int main(int argc, char **argv)
{

    vdk_input::InputManager input;

    std::cout << "Hello world from main module (executable)!!!" << '\n';

    
    input.init();

    vdk_UI::helloUI();
    
    vdk_physics::PhysicsManager* physics = new vdk_physics::PhysicsManager(); //habria que hacer que fuera un singleton pero estamos haciendo pruebas
    physics->initPhysics();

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

    double t = 0; //esto es basura de fisica mientras no tenemos el delta time, hay que borrarlo

    std::ifstream file("Assets/fichero.txt");
    while(true)
    {
        input.update();
        render->renderFrame();
        physics->updatePhyscis(false, t); //pasarle el delta time y no esa guarrada
        t += 0.01;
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