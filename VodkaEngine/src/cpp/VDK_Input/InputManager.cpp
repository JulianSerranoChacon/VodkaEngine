#include <functional>
#include <string>
#include <assert.h>

#include <SDL.h>
#include <SDL_events.h>

#include "DebugMain.h"
#include "InputManager.h"
#include "Window.h"
#include "..\VDK_Utils\VdkException.h"

// #include "Window.h"

vdk_input::InputManager *vdk_input::InputManager::_instance = nullptr;

vdk_input::InputManager *vdk_input::InputManager::getInstance()
{
    return _instance;
}

void vdk_input::InputManager::init(vdk_render::Window* win)
{
    if (_instance == nullptr)
    {
        vdk_debug::log(vdk_debug::getLoc(), "Inicializando Modulo de Input...");
        InputManager* temp = new InputManager();

        try {
            temp->initPriv(win); // La instancia se configura internamente
        }
        catch (...) {
            delete temp; // Si falla la inicialización, la instancia no queda colgando
            throw;
        }

        _instance = temp; // Solo ahora se guarda como instancia válida
        vdk_debug::log(vdk_debug::getLoc(), "Modulo de input inicializado");
    }
}

VDK_API void vdk_input::InputManager::initPriv(vdk_render::Window* win)
{
    // inicializaciones necesarias...
    this->_currentWindow = win;
    // IMPORTANTE el input de sdl necesita de una ventana para funcionar, por ahora se hara una
    // ventana temporal para poder hacer pruebas luego se delegar este trabajo en Ogre
    if (SDL_Init(SDL_INIT_EVENTS | SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER) < 0) {
        throw vdk_Utils::VdkException(SDL_GetError());
    }
    
    // Comprobacion y conexion de los mandos conectados al ordenador
    if (SDL_NumJoysticks() > 0) {
        this->_gamePad = SDL_GameControllerOpen(0);
    }

    this->addUIAction();
}

void vdk_input::InputManager::close()
{
    if(_instance != nullptr)
    {
        vdk_debug::log(vdk_debug::getLoc(), "Cerrando Modulo de Input..." );

        getInstance()->removeUIAction();

        getInstance()->_currentWindow = nullptr;
        if(getInstance()->_gamePad != nullptr)
        {
            SDL_GameControllerClose(getInstance()->_gamePad);
        }
        SDL_QuitSubSystem(SDL_INIT_EVENTS | SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER);
        SDL_Quit();
        // liberaciones necesarias...

        delete _instance;
        _instance = nullptr;
        vdk_debug::log(vdk_debug::getLoc(), "Modulo de Input cerrado");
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
                _actionMap.updateKey(ev);
                break;

            // caso de los botones del raton
            case SDL_MOUSEBUTTONUP:
            case SDL_MOUSEBUTTONDOWN:
                _actionMap.updateButton(ev);
                break;

            // caso del movimiento del raton
            case SDL_MOUSEMOTION:
                _actionMap.updateMouseMotion(ev);
                break;

            // caso de los botones del raton
            case SDL_CONTROLLERBUTTONDOWN:
            case SDL_CONTROLLERBUTTONUP:
                _actionMap.updateControllerButton(ev);
                break;

            // caso de los sticks y los gatillos del mando
            case SDL_CONTROLLERAXISMOTION:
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
                    
                    if (ev.window.event == SDL_WINDOWEVENT_FOCUS_GAINED) {
                        _windowFocused = true;
                        for (auto pair : _focusGainedEvent) {
                            pair.second();
                        }
                    }

                    if (ev.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
                        _windowFocused = false;
                        for (auto pair : _focusLostEvent) {
                            pair.second();
                        }
                    }

                break;
                }
                break;
            case SDL_QUIT:
                _quit = true;
                break;
            default:
                // "Undefined event type " + std::to_string(ev.type) + "\n";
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

VDK_API void vdk_input::InputManager::addUIAction()
{
    addAction(vdk_input::Action::eActionType::BUTTON, "UIMouseButton");
    bindAction(SDL_BUTTON_LEFT, "UIMouseButton");
}

VDK_API void vdk_input::InputManager::removeUIAction() 
{
    removeAction("UIMouseButton");
}

VDK_API void vdk_input::InputManager::lockMouse(bool lock)
{
    _mouseLocked = lock;
    SDL_ShowCursor(_mouseLocked ? SDL_DISABLE : SDL_ENABLE);
    SDL_SetRelativeMouseMode(_mouseLocked ? SDL_TRUE : SDL_FALSE);
}

VDK_API void vdk_input::InputManager::bindFunctionToWindowsFocusGained(const std::string& funcName, std::function<void()> func)
{
    _focusGainedEvent.emplace(funcName, func);
}

VDK_API void vdk_input::InputManager::unbindFunctionToWindowsFocusGained(const std::string& funcName) 
{
    if (_focusGainedEvent.find(funcName) != _focusGainedEvent.end())
        _focusGainedEvent.erase(funcName);
}

VDK_API void vdk_input::InputManager::bindFunctionToWindowsFocusLost(const std::string& funcName, std::function<void()> func)
{
    _focusLostEvent.emplace(funcName, func);
}

VDK_API void vdk_input::InputManager::unbindFunctionToWindowsFocusLost(const std::string& funcName) 
{
    if (_focusLostEvent.find(funcName) != _focusLostEvent.end())
        _focusLostEvent.erase(funcName);
}

bool vdk_input::InputManager::bindAction(SDL_Scancode key, const std::string &name)
{
    Action *ac = _actionMap.getAction(name);
    if(ac == nullptr)
        return false;

    _actionMap.bindAction(key, *ac);

    return true;
}

bool vdk_input::InputManager::unbindAction(SDL_Scancode key, const std::string& name)
{
    Action* ac = _actionMap.getAction(name);
    if (ac == nullptr)
        return false;

    _actionMap.unbindAction(key, *ac);

    return true;
}

bool vdk_input::InputManager::bindAction(SDL_GameControllerButton button, const std::string &name)
{
    Action *ac = _actionMap.getAction(name);
    if(ac == nullptr)
        return false;

    _actionMap.bindAction(button, *ac);

    return true;
}

bool vdk_input::InputManager::unbindAction(SDL_GameControllerButton button, const std::string& name)
{
    Action* ac = _actionMap.getAction(name);
    if (ac == nullptr)
        return false;

    _actionMap.unbindAction(button, *ac);

    return true;
}

bool vdk_input::InputManager::bindAction(uint8_t button, const std::string &name)
{
    assert(button >0 && button <4 && "Los valores del procesado de raton deben ser entre (1 y 3)");
    Action *ac = _actionMap.getAction(name);
    if(ac == nullptr)
        return false;

    _actionMap.bindAction(button, *ac);

    return true;
}

bool vdk_input::InputManager::unbindAction(uint8_t button, const std::string& name)
{
    assert(button > 0 && button < 4 && "Los valores del procesado de raton deben ser entre (1 y 3)");
    Action* ac = _actionMap.getAction(name);
    if (ac == nullptr)
        return false;

    _actionMap.unbindAction(button, *ac);

    return true;
}

bool vdk_input::InputManager::bindAction(SDL_GameControllerAxis axis, const std::string &name)
{
    Action *ac = _actionMap.getAction(name);
    if(ac == nullptr)
        return false;

    _actionMap.bindAction(axis, *ac);

    return true;
}

bool vdk_input::InputManager::unbindAction(SDL_GameControllerAxis axis, const std::string& name)
{
    Action* ac = _actionMap.getAction(name);
    if (ac == nullptr)
        return false;

    _actionMap.unbindAction(axis, *ac);

    return true;
}


bool vdk_input::InputManager::bindAction(const std::string &name)
{
    Action *ac = _actionMap.getAction(name);
    if(ac == nullptr)
        return false;

    _actionMap.bindAction(*ac);

    return true;
}

VDK_API vdk_input::Action *vdk_input::InputManager::addAction(vdk_input::Action::eActionType type,
                                                              const std::string &name)
{
    return _actionMap.addAction(type, name);
}

void vdk_input::InputManager::bindActionToFunc(const std::string &name,
                                               const vdk_input::Action::ActionCall &func,void* ins)
{
    vdk_input::Action::ActionCallList::iterator it;
    vdk_input::Action *act = getAction(name);
    if(act != nullptr)
    {
        act->suscribe(func,ins);
    } else
    {
        vdk_debug::warning(vdk_debug::getLoc(), "Accion no encontrada no se pudo vincular");
    }
}

VDK_API void vdk_input::InputManager::unbindActionToFunc(const std::string &name,
                                                         const vdk_input::Action::ActionCall &func, void* ins)
{
    vdk_input::Action *act = getAction(name);
    if(act != nullptr)
    {
        act->unsuscribe(func,ins);
    } else
    {
        vdk_debug::warning(vdk_debug::getLoc(), "Accion no encontrada no nay nada que desvincular");
    }
}

VDK_API void vdk_input::InputManager::removeAction(const std::string& name) {
    vdk_input::Action* act = getAction(name);
    if (act != nullptr)
    {
        act->unsuscribeAll();
        _actionMap.unbindAction(name);
    }
    else
    {
        vdk_debug::warning(vdk_debug::getLoc(), "Accion no encontrada no nay nada que desvincular");
    }
}

VDK_API void vdk_input::InputManager::setKeyAxis(const std::string &name, SDL_Scancode up,
                                                 SDL_Scancode down, SDL_Scancode left,
                                                 SDL_Scancode right)
{
    vdk_input::Action *act = getAction(name);

    if(act != nullptr)
    {
        act->setKeyAxis(up, down, left, right);
        _actionMap.bindAction(up,*act);
        _actionMap.bindAction(down,*act);
        _actionMap.bindAction(left,*act);
        _actionMap.bindAction(right,*act);
    } else
    {
        vdk_debug::warning(vdk_debug::getLoc(), "Accion no encontrada no nay nada que desvincular");
    }
}

VDK_API void vdk_input::InputManager::unbindKeyAxis(const std::string& name, SDL_Scancode up,
    SDL_Scancode down, SDL_Scancode left,
    SDL_Scancode right) {
    vdk_input::Action* act = getAction(name);

    if (act != nullptr)
    {
        _actionMap.unbindAction(up, *act);
        _actionMap.unbindAction(down, *act);
        _actionMap.unbindAction(left, *act);
        _actionMap.unbindAction(right, *act);
    }
    else
    {
        vdk_debug::warning(vdk_debug::getLoc(), "Accion no encontrada no nay nada que desvincular");
    }
}

VDK_API int vdk_input::InputManager::getWindowHeith()
{
    return _currentWindow->_winInfo.height;
}

VDK_API int vdk_input::InputManager::getWindowWidth()
{
    return _currentWindow->_winInfo.width;
}


