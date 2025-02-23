#pragma once
#ifndef ACTION_MAP_H
#define ACTION_MAP_H

#include <SDL_events.h>
#include <SDL_gamecontroller.h>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include "Action.h"

namespace vdk_input
{

/**
 * @brief Relaciona entradas de input con acciones
 *
 * Un Action map se encarga de relacionar los botones recibidos con una serie de acciones que
 * desencadenaran la llamada a funciones del juego, los datos de las acciones se corresponderan
 * con los ultimos eventos de cada boton
 *
 */
class ActionMap
{
    // TODO gestionar ejes

    using ActionList = std::unordered_map<std::string, Action>;

    struct HashIt
    {
        std::size_t operator()(const ActionList::iterator &it) const noexcept
        {
            return std::hash<std::string>()((*it).second._actionName);
        }
    };

    using ActionItList = std::unordered_set<ActionList::iterator, HashIt>;

public:
    ActionMap();
    ~ActionMap();

    /**
     * @brief enlaza una tecla a una accion indicada (emplear constructora de movimiento)
     * @param key tecla a pulsar para desencadenar la accion
     * @param action accion a vincular
     */
    void bindAction(SDL_Scancode key, Action &&action);

    /**
     * @brief enlaza un boton con la accion inidcada (emplear constructora de movimiento)
     * @param button SDL_GameControllerButton que llamara al evento
     * @param action accion a vincular
     */
    void bindAction(SDL_GameControllerButton button, Action &&action);

    /**
     * @brief enlaza un boton del raton con la accion indicada (emplear constructora de movimiento)
     * @param button indice del boton del raton que llamara al evento
     * @param action accion a vincular
     */
    void bindAction(uint8_t button, Action &&action);

    /**
     * @brief enlaza la accion indicada con el movimiento del raton (emplear constructora de
     * movimiento)
     * @param action accion a vincular
     */
    void bindAction(Action &&action);

    /**
     * @brief elimina la accion indicada por name del mapa de acciones
     * @param name nombre de la accion
     */
    void removeAction(const std::string &name);

    /**
     * @brief recibe el evento de SDL y procesa la informacion
     * @param ev evento de SDL
     */
    void updateKey(SDL_Event &ev);

    /**
     * @brief recibe el evento de SDL y procesa la informacion
     * @param ev evento de SDL
     */
    void updateButton(SDL_Event &ev);

    /**
     * @brief recibe el evento de SDL y procesa la informacion
     * @param ev evento de SDL
     */
    void updateMouseMotion(SDL_Event &ev);

    /**
     * @brief  Recorre la lista de acciones y envia el estado de
     * cada una de ellas si estan marcadas como pendientes de
     * actualizar
     */
    void updateActions();

private:
    /**
     * @brief anyade la accion a la lista de acciones
     * @param action accion a anyadir
     * @return iterador a la lista de acciones
     */
    std::pair<ActionList::iterator, bool> addAction(Action &&action);

    /**
     * @brief Estructura que relaciona las teclas del teclado
     * con una lista de iteradores a acciones
     */
    std::unordered_map<SDL_Scancode, ActionItList> _keyboard;

    /**
     * @brief Estructura que relaciona los botones de un mando
     * con una lista de iteradores a acciones
     */
    std::unordered_map<SDL_GameControllerButton, ActionItList> _gamepadButtons;

    /**
     * @brief Estructura que relaciona los botones del raton
     * con una lista de iteradores a acciones
     */
    std::unordered_map<uint8_t, ActionItList> _mouseButtons;

    /**
     * @brief Lista de iteradores a acciones que dependan de
     * un movimiento de raton
     */
    ActionItList _mouseMotion;

    /**
     * @brief Lista de acciones de Input
     */
    ActionList _actionList;
};

} // namespace vdk_input
#endif // !ACTION_MAP_H
