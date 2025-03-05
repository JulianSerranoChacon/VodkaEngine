#include <iostream>
#include <functional>

#include <SDL.h>
#include <SDL_events.h>
#include <SDL_syswm.h> // Add this include to resolve SDL_SysWMinfo

// Existing code
SDL_SysWMinfo info;
#include "InputManager.h"
#include "Action.h"
#include "RenderMain.h"

vdk_input::InputManager::InputManager()
{
    
}

vdk_input::InputManager::~InputManager()
{
}

void vdk_input::InputManager::init()
{
    std::cout << "Inicializando Modulo de Input\n";
    // IMPORTANTE el input de sdl necesita de una ventana para funcionar, por ahora se hará una
    // ventana temporal para poder hacer pruebas luego se delegará este trabajo en Ogre
    if(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER) < 0)
    {
        std::cerr << SDL_GetError();
    }
    
    SDL_Window* win = SDL_CreateWindow("TestWindow", 200, 200, 1280, 720, SDL_WINDOW_OPENGL);


    //Get the window handles
    SDL_SysWMinfo info;
    SDL_VERSION(&info.version);
    if(!SDL_GetWindowWMInfo(win, &info))
    {
        std::cerr << "Couldn't get window information: " << SDL_GetError() << std::endl;

    }

    #if defined(SDL_VIDEO_DRIVER_WINDOWS)
    _windowIdentifier = info.info.win.window;
    #elif defined(SDL_VIDEO_DRIVER_X11)
    _windowIdentifier = info.info.x11.window;
    #endif

    std::cout << "Window Identifier: " << _windowIdentifier << "\n";

    //Comprobacion y conexion de los mandos conectados al ordenador
    if(SDL_NumJoysticks() > 0)
    {
        _gamePad = SDL_GameControllerOpen(0);
    }


    //EJEMPLO de Action
    Action saluda = Action(Action::ActionType::BUTTON, "Saludo");
    saluda.suscribe(std::bind(&InputManager::hello, this, std::placeholders::_1));

    _actionMap.bindAction(SDL_Scancode::SDL_SCANCODE_H,std::move( saluda));
}

void vdk_input::InputManager::update()
{
    SDL_Event ev;
    //Extraemos de la poll los eventos de input detectados por SDL
    while(SDL_PollEvent(&ev))
    {
        switch(ev.type)
        {
            //caso de teclado
            case SDL_KEYDOWN:
            case SDL_KEYUP:
                std::cout << "key " << ev.key.keysym.sym << " " << ev.key.type << "\n";
                _actionMap.updateKey(ev);
                break;

            //caso de los botones del raton
            case SDL_MOUSEBUTTONUP:
            case SDL_MOUSEBUTTONDOWN:
                std::cout << "mouse button " << ev.button.button << " " << ev.button.type << "\n";
                break;

            //caso del movimiento del raton
            case SDL_MOUSEMOTION:
                std::cout << "mouse motion " << ev.motion.xrel << " " << ev.motion.yrel << "\n";
                break;

            //caso de los botones del raton
            case SDL_CONTROLLERBUTTONDOWN:
            case SDL_CONTROLLERBUTTONUP:
                std::cout << "Controller "
                          << SDL_GameControllerName(
                                 SDL_GameControllerFromInstanceID(ev.cbutton.which))
                          << " button " << (int)ev.cbutton.button << " " << ev.cbutton.type << "\n";
                break;

            //caso de los sticks y los gatillos del mando
            case SDL_CONTROLLERAXISMOTION:
                std::cout << "Controller "
                          << SDL_GameControllerName(
                                 SDL_GameControllerFromInstanceID(ev.cbutton.which))
                          << " axis " << (int)ev.caxis.axis << " " << ev.caxis.value << "\n";
                break;

            //case SDL_JOYBUTTONDOWN:
            //case SDL_JOYBUTTONUP:
            //    std::cout << "Controller "
            //              << SDL_JoystickName(
            //                     SDL_JoystickFromInstanceID(ev.jbutton.which))
            //              << " button " << ev.jbutton.button << " " << ev.jbutton.type << "\n";
            //    break;
            default:
                //std::cout << "Undefined event type " << ev.type << "\n";
                break;
        }
    }
    //process Input
    _actionMap.updateActions();
}

void vdk_input::InputManager::free()
{
    if(_gamePad != nullptr)
    {
        SDL_GameControllerClose(_gamePad);
    }
    SDL_QuitSubSystem(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_JOYSTICK |
                      SDL_INIT_GAMECONTROLLER);
    std::cout << "Modulo de Input cerrado\n";
    SDL_Quit();
}

void vdk_input::InputManager::hello(const Action::ActionContext & ac)
{
    if(std::get<bool>(ac.pressed))
    {
        std::cout << "Hola desde input callback\n";
    }
}
