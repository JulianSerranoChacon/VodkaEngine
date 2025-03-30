#include <fstream>
#include <iostream>
#include <chrono>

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
#include "VDK_EC/ComponentFactory.h"
#include "VDK_BasicComponents/BasicComponentsMain.h"

//Test del wrapper de window
#include "VDK_Window/Window.h"
  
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
    
    //Dejo comentado esto del engineCore de abajo hasta que sepamos como manejarnos bien con eso,
    //despues de hacer las pruebas de funcionamiento de nuestros componentes

    //sino... usar el main loop de verdad
    vdk_main::EngineCore engineCore;
    
    engineCore.initEngine();

    engineCore.loadGame();

    engineCore.runEngine();

    engineCore.freeGame();

    engineCore.freeEngine();

   
    return 0;
}


//de momento tiene lo que tenia antes el main, editar a gusto
void dirtyTest()
{

     vdk_input::InputManager input;

    std::cout << "Hello world from main module (executable)!!!" << '\n';

    vdk_UI::helloUI();

    vdk_render::RenderManager *render;
    render = vdk_render::RenderManager::getInstance();

    render->initRender();     // lo inicializamos
    render->setUpMockScene(); // solo para q se vea alguna escena
    vdk_render::helloRender();

    input.init(render->getWindow());
    /*
    vdk_physics::helloPhysics();

    vdk_sound::helloSound();

    vdk_scripting::helloScripting();

    vdk_scene_loader::helloSceneLoader();
    */

    vdk_EC::helloEC();

    // input.init();

    double t = 0; // esto es basura de fisica mientras no tenemos el delta time, hay que borrarlo

    vdk_physics::PhysicsManager::init();


    vdk_basic_components::helloBasicComponents();
    // vdk_EC::helloEC();
    //antes de registrar los componentes, crear la instancia del componentFactory
    vdk_EC::ComponentFactory::init();
    vdk_EC::ComponentFactory* cf = vdk_EC::ComponentFactory::getInstance();


    // antes de registrar los componentes, crear la instancia del componentFactory
    //vdk_EC::ComponentFactory *cf = new vdk_EC::ComponentFactory();

    // AVISO NO QUITAR EL registerEngineComponents de aqui o sino el SceneCreator no funciona
    vdk_basic_components::registerEngineComponents();
    vdk_scene_loader::helloSceneLoader();


    
    //vdk_UI::helloUI();


    vdk_render::RenderManager* render;
    render = vdk_render::RenderManager::getInstance();

    
    if(vdk_render::RenderManager::getInstance() == nullptr)
        vdk_render::RenderManager::init();

    render->setUpMockScene();    //solo para q se vea alguna escena
    //vdk_render::helloRender();

    vdk_input::InputManager* input;

    // std::cout << "Hello world from main module (executable)!!!" << '\n';

    vdk_input::InputManager::init(render->getWindow());
    input = vdk_input::InputManager::getInstance();

    ///*
    //vdk_physics::helloPhysics();

    //vdk_sound::helloSound();

    //vdk_scripting::helloScripting();

    //vdk_scene_loader::helloSceneLoader();
    //*/

    //vdk_EC::helloEC();

    ////input.init();


    //std::ifstream file("Assets/fichero.txt");
    
    /*
    while (true)
        sound.addSound("Assets/Sonidos/afilador.wav", "afilador", vdk_sound::SOUNDMODE::BIDIMENSIONAL,
                   true);
    sound.playSound("afilador");
    */
    auto lastTime = std::chrono::high_resolution_clock::now();

    std::ifstream file("Assets/fichero.txt");
    while(!input->getQuit())
    {
        auto currentTime = std::chrono::high_resolution_clock::now();
        double deltaTime = (currentTime - lastTime).count();
        // convertimos el tiempo de microsegudnos a segundos
        deltaTime = deltaTime / 1000000000;
        lastTime = currentTime; 

        input.update();
        render->renderFrame();
        vdk_physics::PhysicsManager::getInstance()->updatePhyscis(
            false, t); // pasarle el delta time y no esa guarrada
        t += 0.01;
        
        //sound.update();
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
    vdk_physics::PhysicsManager::close();
    delete render;
}
