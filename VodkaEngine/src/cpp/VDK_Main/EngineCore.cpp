#include "EngineCore.h"

namespace vdk_main {

    void EngineCore::initModules()
    {
        //INIT RENDER

        vdk_render::RenderManager::getInstance()->initRender();    //lo inicializamos
        vdk_render::RenderManager::getInstance()->setUpMockScene();    //solo para q se vea alguna escena
        vdk_render::helloRender();

        auto window = vdk_render::RenderManager::getInstance()->getWindow();

        //INIT INPUT
        input.init();

    }

    void EngineCore::initComponentFactory()
    {
        //INIT EC
        componentFactory = new vdk_EC::ComponentFactory();
    }

    void EngineCore::registerEngineComponents()
    {
        vdk_EC::registerEngineComponents();
    }

    void EngineCore::loadConfig()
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

    void EngineCore::loadDll()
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

    void EngineCore::loadFirstScene()
    {
        loadScene(configData["firstSceneName"]);
    }

    void EngineCore::runMainLoop()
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

    void EngineCore::freeComponentFactory()
    {
        //free ec
        delete componentFactory;
    }

    void EngineCore::freeDll()
    {
        // Liberar la DLL
        FreeLibrary(hModule);
    }

    void EngineCore::freeModules()
    {
        // free input
        input.free();

        // free render
        vdk_render::RenderManager::getInstance()->free();

    }

    void EngineCore::loadScene(std::string sceneName)
    {
        toLoadScenes.push_back(sceneName);
    }

}