#include "Action.h"
#include <algorithm>
#include "DebugMain.h"
#include "InputManager.h"

vdk_input::Action::Action(eActionType type, std::string actionName)
{
    _active = true;
    _actionName = actionName;
    _toUpdate = false;
    _status.type = type;
    if(type != eActionType::AXIS)
    {
        _status.pressed = false;
    } else
    {
        _status.stick = StickStatus();
    }
}

vdk_input::Action::~Action()
{
    _suscribedFunctions.clear();
}

void vdk_input::Action::processEvent(const SDL_Event &ev)
{
}

void vdk_input::Action::updateCalls()
{
    auto it = _suscribedFunctions.begin();
    int size = (int)_suscribedFunctions.size();
    int i = 0;
    for(i;i<size;i++)
    {
        (*it).first(_status);
        ++it;
    }
    if(const StickStatus *st = std::get_if<StickStatus>(&_status.stick))
    {
        _lastStickaStatus = *st;
    }
    _toUpdate = false;
}

void vdk_input::Action::suscribe(ActionCall call,void* ins)
{
    auto it = _suscribedFunctions.begin();

    //Buscamos si la funcion ya esta asociada a la accion
    while(!_suscribedFunctions.empty() && it != _suscribedFunctions.end() &&
          !isTheSameFunction(it,call,ins))
    {
        ++it;
    }
    //Si ya esta la funcion suscrita a la accion
    if(!_suscribedFunctions.empty() && it != _suscribedFunctions.end())
    {
        vdk_debug::warning(vdk_debug::getLoc(), "Funcion {} ya suscrita a esta accion", std::string((*it).first.target_type().name()));
    }
    else {
        _suscribedFunctions.push_back({call,ins});
    }
}

void vdk_input::Action::unsuscribe( ActionCall call, void* ins ) {
    auto it = _suscribedFunctions.begin();
    //buscamos la funcion
    while(!_suscribedFunctions.empty() && it != _suscribedFunctions.end() &&
          !isTheSameFunction(it,call,ins))
    {
        ++it;
    }

    // Si ya esta la funcion suscrita a la accion
    if(!_suscribedFunctions.empty() && it != _suscribedFunctions.end())
    {
        _suscribedFunctions.erase(it);
    }
    else {
        vdk_debug::warning(vdk_debug::getLoc(), "No se vinculo una funcion asi a esta accion");
    }
}

VDK_API void vdk_input::Action::unsuscribeAll() {
    
    _suscribedFunctions.clear();
}

VDK_API void vdk_input::Action::setKeyAxis(SDL_Scancode up, SDL_Scancode down, SDL_Scancode left,
                                           SDL_Scancode right)
{
    _keyAxis.up = up;
    _keyAxis.down = down;
    _keyAxis.left = left;
    _keyAxis.right = right;
}

void vdk_input::Action::processKeyboardEv(SDL_KeyboardEvent &ev)
{
    /*
    Aparentemente todos los process* son el mismo codigo
    pero hace falta diferenciar cada miembro de la union que es Keyboard event
    */
    switch(_status.type)
    {
        case vdk_input::Action::eActionType::BUTTON:
            _toUpdate = std::get<bool>(_status.pressed) != (ev.state == SDL_PRESSED);
            _status.pressed = ev.state == SDL_PRESSED;
            break;
        case vdk_input::Action::eActionType::VALUE:
            if(ev.state == SDL_PRESSED)
            {
                _status.value = 1.0f;
            } else
            {
                _status.value = 0.0f;
            }
            break;
        case vdk_input::Action::eActionType::AXIS:
            if(ev.state == SDL_PRESSED)
            {
                if(ev.keysym.scancode == _keyAxis.up)
                {
                    std::get<Action::StickStatus>(_status.stick).y += 1;
                } else if(ev.keysym.scancode == _keyAxis.down)
                {
                    std::get<Action::StickStatus>(_status.stick).y -= 1;
                } else if(ev.keysym.scancode == _keyAxis.left)
                {
                    std::get<Action::StickStatus>(_status.stick).x -= 1;
                } else if(ev.keysym.scancode == _keyAxis.right)
                {
                    std::get<Action::StickStatus>(_status.stick).x += 1;
                }
            } else
            {
                if(ev.keysym.scancode == _keyAxis.up)
                {
                    std::get<Action::StickStatus>(_status.stick).y -= 1;
                } else if(ev.keysym.scancode == _keyAxis.down)
                {
                    std::get<Action::StickStatus>(_status.stick).y += 1;
                } else if(ev.keysym.scancode == _keyAxis.left)
                {
                    std::get<Action::StickStatus>(_status.stick).x += 1;
                } else if(ev.keysym.scancode == _keyAxis.right)
                {
                    std::get<Action::StickStatus>(_status.stick).x -= 1;
                }
            }
            std::get<Action::StickStatus>(_status.stick).y =
                std::clamp(std::get<Action::StickStatus>(_status.stick).y, -1.0f, 1.0f);
            std::get<Action::StickStatus>(_status.stick).x =
                std::clamp(std::get<Action::StickStatus>(_status.stick).x, -1.0f, 1.0f);
            break;
        default:
            break;
    }
}

void vdk_input::Action::processMouseButtonEv(SDL_MouseButtonEvent &ev)
{
    switch(_status.type)
    {
        case vdk_input::Action::eActionType::BUTTON:
            _status.pressed = ev.state == SDL_PRESSED;
            _status.mouse.x = (float)ev.x;
            _status.mouse.y = (float)ev.y;
            
            _status.mouse.relX = 0;
            _status.mouse.relY = 0;
            //_status.pressed = ev.state == SDL_PRESSED;
            break;
        case vdk_input::Action::eActionType::VALUE:
            if(ev.state == SDL_PRESSED)
            {
                _status.value = 1.0f;
            } else
            {
                _status.value = 0.0f;
            }
            _status.mouse.x = (float)ev.x;
            _status.mouse.y = (float)ev.y;
            _status.mouse.relY = 0;
            _status.mouse.relX = 0;
            break;
        default:
            break;
    }
}

void vdk_input::Action::processMouseMotion(SDL_MouseMotionEvent &ev)
{
    switch(_status.type)
    {
        case vdk_input::Action::eActionType::VALUE:
        case vdk_input::Action::eActionType::AXIS: {

            _status.mouse.x = (float)ev.x;
            _status.mouse.y = (float)ev.y;
            _status.mouse.relX = ev.xrel*
                vdk_input::InputManager::getInstance()->getMouseSense() / 
                vdk_input::InputManager::getInstance()->getWindowWidth();
            _status.mouse.relY = ev.yrel* 
                vdk_input::InputManager::getInstance()->getMouseSense() / 
                vdk_input::InputManager::getInstance()->getWindowHeith();
            _status.mouse.relX = std::clamp(_status.mouse.relX, -1.0f, 1.0f);
            _status.mouse.relY = std::clamp(_status.mouse.relY, -1.0f, 1.0f)*-1;
            StickStatus& stick = std::get<vdk_input::Action::StickStatus>(_status.stick);
            stick.x = _status.mouse.relX;
            stick.y = _status.mouse.relY;
            break;
        }
        default:
            break;
    }
}

void vdk_input::Action::processControllerButton(SDL_ControllerButtonEvent &ev)
{
    switch(_status.type)
    {
        case vdk_input::Action::eActionType::BUTTON:
            _status.pressed = ev.state == SDL_PRESSED;
            break;
        case vdk_input::Action::eActionType::VALUE:
            if(ev.state == SDL_PRESSED)
            {
                _status.value = 1.0f;
            } else
            {
                _status.value = 0.0f;
            }
            break;
        default:
            break;
    }
}

void vdk_input::Action::processControllerAxis(SDL_ControllerAxisEvent &ev)
{
    switch(_status.type)
    {
        case vdk_input::Action::eActionType::BUTTON:
            _status.pressed = abs(ev.value) > _deadzone;
            break;
        case vdk_input::Action::eActionType::VALUE:
            if(ev.value > _deadzone)
            {
                _status.value = (float)(ev.value - _deadzone) / (SDL_JOYSTICK_AXIS_MAX - _deadzone);
            } else if(ev.value < -_deadzone)
            {
                _status.value =
                    -(float)(ev.value + _deadzone) / (SDL_JOYSTICK_AXIS_MIN + _deadzone);
            } else
            {
                _status.value = 0.0f;
            }

            break;
        case vdk_input::Action::eActionType::AXIS:
        {
            // en funcion de la paridad se actualiza el eje x o el eje y
            float &stick = ev.axis % 2 == 0 ? std::get<Action::StickStatus>(_status.stick).x
                                            : std::get<Action::StickStatus>(_status.stick).y;
            if(ev.value > _deadzone)
            {
                stick = (float)(ev.value - _deadzone) / (SDL_JOYSTICK_AXIS_MAX - _deadzone);
            } else if(ev.value < -_deadzone)
            {
                stick = -(float)(ev.value - _deadzone) / (SDL_JOYSTICK_AXIS_MIN - _deadzone);
            } else
            {
                // TODO gestionar una manera de que solo se notifique una vez cuando se llega al
                // valor 0.0f 0.0f en un stick _toUpdate =
                // std::get<Action::StickStatus>(_status.stick).x != 0.0f ||
                //             std::get<Action::StickStatus>(_status.stick).y != 0.0f;
                if(_lastStickaStatus.x == 0.0f && _lastStickaStatus.y == 0.0f)
                {
                    _toUpdate = false;
                }

                stick = 0.0f;
            }
            if (ev.axis % 2 != 0) {
                stick *= -1;
            }
        }
        break;
        default:
            break;
    }
}

bool vdk_input::Action::isTheSameFunction(ActionCallList::iterator it,ActionCall call, void* ins)
{
    return ((*it).first.target<void (*)(const ActionContext&)>() == call.target<void (*)(const ActionContext&)>() &&
        (*it).second == ins);
}
