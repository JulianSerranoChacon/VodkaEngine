#include <fstream>
#include <iostream>

#include "VDK_Input/InputManager.h"
#include "VDK_Physics/PhysicsMain.h"
#include "VDK_Render/RenderMain.h"
#include "VDK_Scripting/ScriptingMain.h"
#include "VDK_Sound/SoundMain.h"
#include "VDK_UI/UI_Main.h"
#include "VDK_SceneLoader/SceneLoaderMain.h"
#include "VDK_EC/EC_Main.h"

//Test del wrapper de window
#include "VDK_Render/Window.h"

int main(int argc, char **argv)
{

    vdk_input::InputManager input;
    vdk_sound::SoundManager soundManager;

    std::cout << "Hello world from main module (executable)!!!" << '\n';

    //vdk_input::helloInput();

    vdk_UI::helloUI();

    vdk_render::RenderManager* render;
    render = vdk_render::RenderManager::getInstance();

    //TEMP: pasa la ventana al render de ogre
    render->setWindowHandle(input.getWindowHandle());

    render->initRender();    //lo inicializamos
    render->setUpMockScene();    //solo para q se vea alguna escena
    vdk_render::helloRender();

    vdk_physics::helloPhysics();

    //vdk_sound::helloSound();

    vdk_scripting::helloScripting();

    vdk_scene_loader::helloSceneLoader();

    vdk_EC::helloEC();

    //input.init();

    soundManager.init();

    std::ifstream file("Assets/fichero.txt");
    soundManager.addSound("Assets/Sonidos/iceCreamTruck.wav", "ice", vdk_sound::SOUNDMODE::DEFAULT,false);
    soundManager.addSound("Assets/Sonidos/afilador.wav", "afilador", vdk_sound::SOUNDMODE::DEFAULT,true);
    soundManager.playSound("ice");
    soundManager.playSound("afilador");
    while(true)
    {
        input.update();
        soundManager.update();
        render->renderFrame();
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
    soundManager.free();
    delete render;
    return 0;
}