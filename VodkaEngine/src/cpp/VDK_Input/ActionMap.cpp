#include "ActionMap.h"

#include "DebugMain.h"

vdk_input::ActionMap::ActionMap()
{
}

vdk_input::ActionMap::~ActionMap()
{
}

void vdk_input::ActionMap::bindAction(SDL_Scancode key, Action &action)
{
    //anyade la accion a la lista de acciones
    auto ref = _actionList.insert(std::pair<std::string,Action>(action._actionName,std::move(action)));
    //busca la entrada de la tecla en el diccionario
    auto it = _keyboard.find(key);
    //si no esta la clave se crea una entrada con una lista vacia
    if (it == _keyboard.end()) {
       it = _keyboard.insert({key, ActionItList()}).first;
    }
    //anyade la accion a la lista de la tecla correspondiente
    (*it).second.insert(ref.first);
}

void vdk_input::ActionMap::bindAction(SDL_GameControllerButton button, Action &action)
{
    auto ref = addAction(std::move(action));
    // busca la entrada del boton en el diccionario
    auto it = _gamepadButtons.find(button);
    //si no esta la clave se crea una entrada con una lista vacia
    if(it == _gamepadButtons.end())
    {
        it = _gamepadButtons.insert({button, ActionItList()}).first;
    }
    // anyade la accion a la lista del boton correspondiente
    (*it).second.insert(ref.first);

}

void vdk_input::ActionMap::bindAction(uint8_t button, Action &action)
{
    // anyade la accion a la lista de acciones
    auto ref = _actionList.insert(std::pair<std::string, Action>(action._actionName, std::move(action)));
    // busca la entrada del boton en el diccionario
    auto it = _mouseButtons.find(button);
    // si no esta la clave se crea una entrada con una lista vacia
    if(it == _mouseButtons.end())
    {
        it = _mouseButtons.insert({button, ActionItList()}).first;
    }
    // anyade la accion a la lista
    (*it).second.insert(ref.first);
}

void vdk_input::ActionMap::bindAction(SDL_GameControllerAxis axis, Action &action)
{
    // anyade la accion a la lista de acciones
    auto ref = addAction(std::move(action));
    //busca la entrada del eje en el diccionario
    auto it = _gamepadAxis.find(axis);

    if(it == _gamepadAxis.end())
    {
        it = _gamepadAxis.insert({axis, ActionItList()}).first;
    }
    //anyade la accion a la lista de acciones de ese eje
    (*it).second.insert(ref.first);
}

void vdk_input::ActionMap::bindAction(Action &action)
{
    // anyade la accion a la lista de acciones
    auto ref = addAction(std::move(action));
    _mouseMotion.insert(ref.first);
}

void vdk_input::ActionMap::removeAction(const std::string &name)
{
    if(_actionList.count(name)>0)
    {
        auto it = _actionList.find(name);
        // elimina la referencia a la accion que pueda haber en alguno de los mapas
        
        //por cada tecla del diccionario intentamos eliminiar la accion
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

        _mouseMotion.erase(it);

        // elimina la accion de la lista de acciones
        _actionList.erase(it);
    }
}

void vdk_input::ActionMap::updateKey(SDL_Event &ev)
{
    //Si la tecla tiene alguna accion relacionada
    if(_keyboard.find(ev.key.keysym.scancode) != _keyboard.end())
    {
        for (auto a : _keyboard.at(ev.key.keysym.scancode)){
            (*a).second.processKeyboardEv(ev.key);
            (*a).second._toUpdate = true;
        }
    }
}

void vdk_input::ActionMap::updateButton(SDL_Event &ev)
{
    // Si el boton tiene alguna accion relacionada
    if(_mouseButtons.find(ev.button.button) != _mouseButtons.end())
    {
        for(auto a : _mouseButtons.at(ev.button.button))
        {
            (*a).second.processMouseButtonEv(ev.button);
            (*a).second._toUpdate = true;
        }
    }
}

void vdk_input::ActionMap::updateMouseMotion(SDL_Event &ev)
{
    for(auto a : _mouseMotion)
    {
        (*a).second.processMouseMotion(ev.motion);
        (*a).second._toUpdate = true;
    }
}

void vdk_input::ActionMap::updateControllerButton(SDL_Event &ev)
{
    // Si el boton tiene alguna accion relacionada
    if(_gamepadButtons.find((SDL_GameControllerButton)ev.cbutton.button) != _gamepadButtons.end())
    {
        for(auto a : _gamepadButtons.at((SDL_GameControllerButton)ev.cbutton.button))
        {
            (*a).second.processControllerButton(ev.cbutton);
            (*a).second._toUpdate = true;
        }
    }
}

void vdk_input::ActionMap::updateControllerAxis(SDL_Event &ev)
{
    if(_gamepadAxis.find((SDL_GameControllerAxis)ev.caxis.axis) != _gamepadAxis.end())
    {
        for(auto a : _gamepadAxis.at((SDL_GameControllerAxis)ev.caxis.axis))
        {
            (*a).second.processControllerAxis(ev.caxis);
            (*a).second._toUpdate = true;
        }
    }
}

void vdk_input::ActionMap::updateActions()
{
    for(auto& a : _actionList)
    {
        if(a.second._toUpdate)
        {
            a.second.updateCalls();
        }
    }
}

vdk_input::Action *vdk_input::ActionMap::getAction(const std::string& name)
{
    if (_actionList.find( name ) != _actionList.end()) {
        return &_actionList.at(name);
    }
    else {
        vdk_debug::warning("Action no encontrada");
        return nullptr;
    }
}

std::pair<vdk_input::ActionMap::ActionList::iterator, bool> vdk_input::ActionMap::addAction(vdk_input::Action &&action)
{
    return _actionList.insert(std::pair<std::string, Action>(action._actionName, std::move(action)));
}
