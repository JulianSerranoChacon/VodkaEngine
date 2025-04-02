#include <functional>
#include <iostream>
#include <string>

#include <SDL.h>
#include <SDL_events.h>
#include <SDL_syswm.h>

#include <SDL_syswm.h>

#include "Action.h"
#include "DebugMain.h"
#include "InputManager.h"
#include "RenderMain.h"
#include "Window.h"

// #include "Window.h"

vdk_input::InputManager *vdk_input::InputManager::_instance = nullptr;

vdk_input::InputManager *vdk_input::InputManager::getInstance()
{
    return _instance;
}

void vdk_input::InputManager::init(vdk_render::Window *win)
{
    if(_instance == nullptr)
    {
        _instance = new InputManager();

        // inicializaciones necesarias...
        getInstance()->_currentWindow = win;
        vdk_debug::log("Inicializando Modulo de Input");
        // IMPORTANTE el input de sdl necesita de una ventana para funcionar, por ahora se har� una
        // ventana temporal para poder hacer pruebas luego se delegar� este trabajo en Ogre
        if(SDL_Init(SDL_INIT_EVENTS | SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER) < 0)
        {
            vdk_debug::error(SDL_GetError());
        }

        // Comprobacion y conexion de los mandos conectados al ordenador
        if(SDL_NumJoysticks() > 0)
        {
            getInstance()->_gamePad = SDL_GameControllerOpen(0);
        }
    }
}

void vdk_input::InputManager::close()
{
    if(_instance != nullptr)
    {
        getInstance()->_currentWindow = nullptr;
        if(getInstance()->_gamePad != nullptr)
        {
            SDL_GameControllerClose(getInstance()->_gamePad);
        }
        SDL_QuitSubSystem(SDL_INIT_EVENTS | SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER);
        vdk_debug::log("Modulo de Input cerrado");
        SDL_Quit();
        // liberaciones necesarias...

        delete _instance;
        _instance = nullptr;
    }
}

void vdk_input::InputManager::update()
{
    SDL_Event ev;
    // Extraemos de la poll los eventos de input detectados por SDL
    while(SDL_PollEvent(&ev))
    {
        switch(ev.type)
        {
            // caso de teclado
            case SDL_KEYDOWN:
            case SDL_KEYUP:
                // std::cout << "key " << ev.key.keysym.sym << " " << ev.key.type << "\n";
                _actionMap.updateKey(ev);
                break;

            // caso de los botones del raton
            case SDL_MOUSEBUTTONUP:
            case SDL_MOUSEBUTTONDOWN:
                // std::cout << "mouse button " << (int)ev.button.button << " " << ev.button.type
                //           << "\n";
                _actionMap.updateButton(ev);
                break;

            // caso del movimiento del raton
            case SDL_MOUSEMOTION:
                _actionMap.updateMouseMotion(ev);
                break;

            // caso de los botones del raton
            case SDL_CONTROLLERBUTTONDOWN:
            case SDL_CONTROLLERBUTTONUP:
                // std::cout << "Controller "
                //           << SDL_GameControllerName(
                //                  SDL_GameControllerFromInstanceID(ev.cbutton.which))
                //           << " button " << (int)ev.cbutton.button << " " << ev.cbutton.type <<
                //           "\n";
                _actionMap.updateControllerButton(ev);
                break;

            // caso de los sticks y los gatillos del mando
            case SDL_CONTROLLERAXISMOTION:
                // std::cout << "Controller "
                //           << SDL_GameControllerName(
                //                  SDL_GameControllerFromInstanceID(ev.cbutton.which))
                //           << " axis " << (int)ev.caxis.axis << " " << ev.caxis.value << "\n";
                _actionMap.updateControllerAxis(ev);
                break;

            case SDL_CONTROLLERDEVICEADDED:
                if(_gamePad == nullptr)
                    _gamePad = SDL_GameControllerOpen(ev.cdevice.which);
                break;

            case SDL_CONTROLLERDEVICEREMOVED:
                if(_gamePad == SDL_GameControllerFromInstanceID(ev.cdevice.which))
                {
                    SDL_GameControllerClose(_gamePad);
                    _gamePad = nullptr;
                }
                break;
            case SDL_WINDOWEVENT:
                if(_currentWindow != nullptr)
                {
                    _currentWindow->manageWindowEv(ev.window);
                }
                break;
            case SDL_QUIT:
                _quit = true;
                break;
            // case SDL_JOYBUTTONDOWN:
            // case SDL_JOYBUTTONUP:
            //     std::cout << "Controller "
            //               << SDL_JoystickName(
            //                      SDL_JoystickFromInstanceID(ev.jbutton.which))
            //               << " button " << ev.jbutton.button << " " << ev.jbutton.type << "\n";
            //     break;
            default:
                // std::cout << "Undefined event type " << ev.type << "\n";
                break;
        }
    }
    // process Input
    _actionMap.updateActions();
}


vdk_input::Action *vdk_input::InputManager::getAction(const std::string &name)
{
    vdk_input::Action *ac = _actionMap.getAction(name);
    if(ac != nullptr)
    {
        return ac;
    } else
    {
        return nullptr;
    }
}

void vdk_input::InputManager::hello(const Action::ActionContext &ac)
{
    if(std::get<bool>(ac.pressed))
    {
        vdk_debug::log("Hola has pulsado una tecla");
    } else
    {
        vdk_debug::log("Hola has soltado una tecla");
    }
}

void vdk_input::InputManager::stickTest(const Action::ActionContext &ac)
{
    Action::StickStatus st = std::get<Action::StickStatus>(ac.stick);
    vdk_debug::log("Stick Value " + std::to_string(st.x) + " " + std::to_string(st.y));
}

void vdk_input::InputManager::mouseTest(const Action::ActionContext &ac)
{
    if(std::get<bool>(ac.pressed))
    {
        vdk_debug::log("Mouse X Position: " + std::to_string(ac.mouse.x));
    }
}

void vdk_input::InputManager::controllerButtonTest(const Action::ActionContext &ac)
{
    if(std::get<bool>(ac.pressed))
    {
        vdk_debug::log("Salto");
    }
}

void vdk_input::InputManager::testSound(const Action::ActionContext &ac)
{
    if(std::get<bool>(ac.pressed))
    {

        vdk_debug::log("Aqui va un sonido");
    }
}

void vdk_input::InputManager::testMouse(const Action::ActionContext &cont)
{
    vdk_debug::log("mouse rel X: " + std::to_string(cont.mouse.relX) +
                   " mouse rel Y: " + std::to_string(cont.mouse.relX));
}

bool vdk_input::InputManager::bindAction(SDL_Scancode key, const std::string &name)
{
    Action *ac = _actionMap.getAction(name);
    if(ac == nullptr)
        return false;

    _actionMap.bindAction(key, *_actionMap.getAction(name));

    return true;
}

bool vdk_input::InputManager::bindAction(SDL_GameControllerButton button, const std::string &name)
{
    Action *ac = _actionMap.getAction(name);
    if(ac == nullptr)
        return false;

    _actionMap.bindAction(button, *_actionMap.getAction(name));

    return true;
}

bool vdk_input::InputManager::bindAction(uint8_t button, const std::string &name)
{
    Action *ac = _actionMap.getAction(name);
    if(ac == nullptr)
        return false;

    _actionMap.bindAction(button, *_actionMap.getAction(name));

    return true;
}

bool vdk_input::InputManager::bindAction(SDL_GameControllerAxis axis, const std::string &name)
{
    Action *ac = _actionMap.getAction(name);
    if(ac == nullptr)
        return false;

    _actionMap.bindAction(axis, *_actionMap.getAction(name));

    return true;
}

bool vdk_input::InputManager::bindAction(const std::string &name)
{
    Action *ac = _actionMap.getAction(name);
    if(ac == nullptr)
        return false;

    _actionMap.bindAction(*_actionMap.getAction(name));

    return true;
}

VDK_API void vdk_input::InputManager::generateDefaultActionMap()
{
    /*Creacion y asignacion de acciones con sus respectivas funciones*/
    Action saluda = Action(Action::eActionType::BUTTON, "Saludo");
    // saluda.suscribe(std::bind(&InputManager::hello, this, std::placeholders::_1));
    bindActionToFunc(saluda, &InputManager::hello, _instance);
    Action stick = Action(Action::eActionType::AXIS, "LefStick");
    bindActionToFunc(stick, &InputManager::stickTest, _instance);
    Action mouse = Action(Action::eActionType::BUTTON, "Raton");
    // mouse.suscribe(std::bind(&InputManager::mouseTest, this, std::placeholders::_1));
    bindActionToFunc(mouse, &InputManager::mouseTest, _instance);
    Action jump = Action(Action::eActionType::BUTTON, "Jump");
    bindActionToFunc(jump, &InputManager::controllerButtonTest, _instance);
    // esto es para que julian y pablo testeeen sonido
    Action sound = Action(Action::eActionType::BUTTON, "TestSound");
    bindActionToFunc(sound, &InputManager::testSound, _instance);
    Action mouseMot = Action(Action::eActionType::AXIS, "MouseMotionTest");
    bindActionToFunc(mouseMot, &InputManager::testMouse, _instance);
    stick.setKeyAxis(SDL_SCANCODE_W, SDL_SCANCODE_S, SDL_SCANCODE_A, SDL_SCANCODE_D);
    


    /*Asociacion de acciones con inputs*/
    getInstance()->_actionMap.bindAction(SDL_SCANCODE_H, saluda);
    getInstance()->_actionMap.bindAction(1, mouse);
    getInstance()->_actionMap.bindAction(SDL_CONTROLLER_BUTTON_A, jump);

    // Inputs para el test de equipo sonido PARA SONIDO
    getInstance()->_actionMap.bindAction(SDL_CONTROLLER_BUTTON_B, sound);
    //_actionMap.bindAction(SDL_SCANCODE_S, sound);
    getInstance()->_actionMap.bindAction(3, sound);
    getInstance()->_actionMap.bindAction(mouseMot);

    getInstance()->_actionMap.bindAction(SDL_CONTROLLER_AXIS_LEFTX, stick);
    getInstance()->_actionMap.bindAction(SDL_CONTROLLER_AXIS_LEFTY, stick);
    getInstance()->_actionMap.bindAction(SDL_SCANCODE_W,stick);
    getInstance()->_actionMap.bindAction(SDL_SCANCODE_S,stick);
    getInstance()->_actionMap.bindAction(SDL_SCANCODE_A,stick);
    getInstance()->_actionMap.bindAction(SDL_SCANCODE_D,stick);
}
