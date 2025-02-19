#include "ActionMap.h"
#include "Action.h"
#include <algorithm>

vdk_input::ActionMap::ActionMap()
{
}

vdk_input::ActionMap::~ActionMap()
{
}

void vdk_input::ActionMap::bindAction(SDL_Scancode key, Action &action)
{
    auto ref = _actionList.insert(std::move(action));
    _keyboard[key].insert(ref.first);
}

void vdk_input::ActionMap::bindAction(SDL_GameControllerButton button, Action &action)
{
}

void vdk_input::ActionMap::bindAction(uint8_t key, Action &action)
{
}

void vdk_input::ActionMap::removeAction(const std::string &name)
{
    // buscamos si existe una accion con ese nombre
    ActionList::iterator it = _actionList.begin();
    while(it != _actionList.end() && (*it)._actionName != name)
    {
        ++it;
    }

    if(it != _actionList.end())
    {

        // elimino la referencia a la accion que pueda haber en alguno de los mapas
        for(auto &k : _keyboard)
        {
            k.second.erase(it);
        }

        for(auto &b : _gamepadButtons)
        {
            b.second.erase(it);
        }

        for(auto &b : _mouseButtons)
        {
            b.second.erase(it);
        }

        // eliminamos la accion de la lista de acciones
        _actionList.erase(it);
    }
}
