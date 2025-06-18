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
 * con los ultimo estado del boton tras procesar todos los eventos de entrada
 *
 */
class ActionMap
{
    // TODO Permitir bindig atraves de strings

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
    // por ahora no esta en uso pero seguramente se cambie para facilitar la gestion de los
    // joysticks
    enum class eButtonAxis {
        /**
         * @brief Corresponde a la conposicon de SDL_CONTROLLER_AXIS_LEFTX y
         * SDL_CONTROLLER_AXIS_LEFTY
         */
        LEFT_STICK,
        /**
         * @brief Corresponde a la conposicon de SDL_CONTROLLER_AXIS_RIGHTX y
         * SDL_CONTROLLER_AXIS_RIGHTY
         */
        RIGHT_STICK,
        /**
         * @brief Gatillo izquierdo (LT o R2)
         */
        LEFT_TRIGGER,
        /**
         * @brief Gatillo derecho (RT o R2)
         */
        RIGT_TRILGGER
    };

    ActionMap();
    ~ActionMap();

    /**
     * @brief enlaza una tecla a una accion indicada (emplear constructora de movimiento)
     * @param key tecla a pulsar para desencadenar la accion
     * @param action accion a vincular
     */
    void bindAction(SDL_Scancode key, Action &action);

    /**
     * @brief desenlaza una tecla SDL a una accion
     */
    void unbindAction(SDL_Scancode key, Action &action);

    /**
     * @brief enlaza un boton con la accion inidcada (emplear constructora de movimiento)
     * @param button SDL_GameControllerButton que llamara al evento
     * @param action accion a vincular
     */
    void bindAction(SDL_GameControllerButton button, Action &action);

    /**
     * @brief desenlaza una tecla SDL_GAMECONTROLLER a una accion
     */
    void unbindAction(SDL_GameControllerButton button, Action &action);

    /**
     * @brief enlaza un boton del raton con la accion indicada (emplear constructora de movimiento)
     * @param button indice del boton del raton que llamara al evento
     * @param action accion a vincular
     */
    void bindAction(uint8_t button, Action &action);

    /**
     * @brief desenlaza un boton del ratón a una accion
     */
    void unbindAction(uint8_t button, Action& action);
    /**
     * @brief enlaza un eje del mando con la accion indicada (emplear constructora de movimiento)
     * @param axis identificador de los ejes disponobles en el mando
     * @param action accion a vincular
     */
    void bindAction(SDL_GameControllerAxis axis, Action &action);

    /**
     * @brief desenlaza un SDL_GameControllerAxis a una accion
     */
    void unbindAction(SDL_GameControllerAxis axis, Action& action);

    /**
     * @brief enlaza la accion indicada con el movimiento del raton (emplear constructora de
     * movimiento)
     * @param action accion a vincular
     */
    void bindAction(Action &action);

    /**
     * @brief elimina la accion indicada por name del mapa de acciones
     * @param name nombre de la accion
     */
    void unbindAction(const std::string &name);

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
     * @brief recibe el evento de SDL y procesa la informacion
     * @param ev evento de SDL
     */
    void updateControllerButton(SDL_Event &ev);

    /**
     * @brief recibe el evento de SDL y procesa la informacion
     * @param ev evento de SDL
     */
    void updateControllerAxis(SDL_Event &ev);

    /**
     * @brief  Recorre la lista de acciones y envia el estado de
     * cada una de ellas si estan marcadas como pendientes de
     * actualizar
     */
    void updateActions();

    /**
     * @brief Devuelve un puntero a Action si existe una registrada con ese nombre
     * si no devuelve nullptr
     * @param name nombre de la acción
     * @return Puntero a Action con el name. En caso de no existir devuelve nullptr
     */
    Action *getAction(const std::string &name);

    /**
     * @brief Agrega una accion a la lista de acciones del mapa
     * @param type Tipo de la accion
     * @param name Nombre de la accion
     * @return Puntero a la accion
     */
    Action *addAction(vdk_input::Action::eActionType type, const std::string &name);

    VDK_API void freeActions();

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
     * @brief Estructura que relaciona los ejes de un mando
     * con una lista de iteradores a acciones
     */
    std::unordered_map<SDL_GameControllerAxis, ActionItList> _gamepadAxis;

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
