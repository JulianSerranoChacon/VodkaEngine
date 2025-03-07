#include <fstream>
#include <iostream>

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

#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>

#include <Windows.h>

#include <VDK_EC/ComponentFactory.h>
#include <VDK_EC/Scene.h>

//config data
std::unordered_map<std::string, std::string> configData;



vdk_input::InputManager input;

vdk_EC::ComponentFactory* componentFactory;

HMODULE hModule;

bool useMainLoop = true;


std::vector<vdk_EC::Scene> scenes;
std::vector<std::string> toUnloadScenes;
std::vector<std::string> toLoadScenes;


// !TEMPORAL!: llamar a esto si se quiere hacer testeo directamente de funciones sin usar el bucle principal
void dirtyTest();


//inicializa los modulos
void initModules();

void initComponentFactory();

//registra los modulos del motor a la factoria
void registerEngineComponents();

//cargar la configuracion del fichero .cfg (nombre dllJuego, escena inicial...)
void loadConfig();

//cargar la dll del juego explicitamente y registrar sus componentes
void loadDll();

void loadFirstScene();

void runMainLoop();

//debe hacerse antes de liberar la dll del juego
void freeComponentFactory();

void freeDll();

void freeModules();

void loadScene(std::string sceneName);


int main(int argc, char **argv)
{

    if (!useMainLoop) {
        dirtyTest();
        return 0;
    }

    //sino... usar el main loop de verdad

    initModules();

    initComponentFactory();

    registerEngineComponents();

    loadConfig();

    loadDll();

    loadFirstScene();

    runMainLoop();

    freeComponentFactory();

    freeDll();

    freeModules();

    return 0;
}


//de momento tiene lo que tenia antes el main, editar a gusto
void dirtyTest()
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
    while (true)
    {
        input.update();
        render->renderFrame();
    }


    input.free();
    return;
}

void initModules()
{
    //INIT RENDER

    vdk_render::RenderManager::getInstance()->initRender();    //lo inicializamos
    vdk_render::RenderManager::getInstance()->setUpMockScene();    //solo para q se vea alguna escena
    vdk_render::helloRender();

    auto window = vdk_render::RenderManager::getInstance()->getWindow();

    //INIT INPUT
    input.init();

}

void initComponentFactory()
{
    //INIT EC
    componentFactory = new vdk_EC::ComponentFactory();
}

void registerEngineComponents()
{
    vdk_EC::registerEngineComponents();
}

void loadConfig()
{
    std::ifstream file("vdk_engine.cfg"); // Cambia esto al nombre real del archivo
    if (!file) {
        std::cerr << "No se pudo abrir el archivo de configuraci�n." << std::endl;
    }

    std::string line;

    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string key, value;

        if (std::getline(iss, key, ':') && std::getline(iss >> std::ws, value)) {
            configData[key] = value;
        }
    }

    file.close();

    // Acceder a los valores leidos
    std::cout << "gameDllName: " << configData["gameDllName"] << std::endl;
    std::cout << "firstSceneName: " << configData["firstSceneName"] << std::endl;
    std::cout << "scenesPath: " << configData["scenesPath"] << std::endl;
}

void loadDll()
{
    hModule = LoadLibraryA(configData["gameDllName"].c_str());

    if (!hModule) {
        std::cerr << "Error al cargar la dll del juego con nombre: " << configData["gameDllName"] 
            << " C�digoError: " << GetLastError() << std::endl;

        return;
    }

    auto miFuncion = reinterpret_cast<void (*)()>(GetProcAddress(hModule, "registerComponents"));
    //auto miFuncion = (void (*)()) GetProcAddress(hModule, "registerComponents");
    

    if (!miFuncion) {
        std::cerr << "Error al obtener la funci�n. C�digo: " << GetLastError() << std::endl;
        FreeLibrary(hModule);
        return;
    }
    miFuncion();

  




}

void loadFirstScene()
{
    loadScene(configData["firstSceneName"]);
}

void runMainLoop()
{
    /*
    while (!exit) {

        lastTime = currTime
        currTime = getTime
        deltaTime = currTime - lastTime


        handleEvents for (scene : scenes)

        if (fixedDeltaTime) {

            fixedUpdate() for (scene : scenes)

        }

        update for (scene : scenes)
        render for (scene : scenes)

        refreshLists for (scene : scenes)
        changeScenes
    }
    */

}

void freeComponentFactory()
{
    //free ec
    delete componentFactory;
}

void freeDll()
{
    // Liberar la DLL
    FreeLibrary(hModule);
}



void freeModules()
{
    // free input
    input.free();

    // free render
    vdk_render::RenderManager::getInstance()->free();

}

void loadScene(std::string sceneName)
{
    toLoadScenes.push_back(sceneName);
}
