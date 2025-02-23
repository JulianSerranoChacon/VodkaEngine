#pragma once
#ifndef ACTION_H
#define ACTION_H
#include <SDL_events.h>
#include <functional>
#include <list>
#include <string>
#include <variant>

namespace vdk_input
{
class ActionMap;

/**
 * @brief Clase que almacena el concepto accion
 * Una accion relaciona una serie de inputs (Esto se hara mediante uno o varios hashmaps) con una
 * serie de callbacks
 */
class Action
{
    friend ActionMap;

public:
    /**
     * @brief Forma en la que se procesaran los eventos pasados por SDL
     * 
     */
    enum class ActionType {
        /**
         * @brief  solo detecta el estado pulsado o no pulsado
         */
        BUTTON, 
        /**
         * @brief asocia un valor numerico entre 0 y 1 en funcion de la funcion entrante
         */
        VALUE,
        /**
         * @brief acutializa la informacion segun ejes
         */
        AXIS };

    /**
     * @brief Scruct que contiene datos pertinentes de la informacion del raton
     */ 
    struct MouseStatus
    {
        /**
         * @brief Posicion del raton en la ventana
         */
        float x;

        /**
         * @brief Movimiento del raton en la ventana
         */
        float relX;
    };

    /**
     * @brief Contiene la informacion que se le pasara a las funciones que esten asociadas a la accion
     */
    struct ActionContext
    {

        /**
         * @brief Procesado que va a tener la accion
         */
        ActionType type = ActionType::BUTTON;

        /**
         * @brief datos del estado de la accion dependiedo del procesado que va a tener
         */
        std::variant<bool, float> pressed, value;

        /**
         * @brief datos del estado actual del raton
         */
        MouseStatus mouse;
    };

#pragma region cuestiones para uso de hashmap

    bool operator==(const Action &action) const { return _actionName == action._actionName; }

    struct HashFunction
    {
        size_t operator()(const Action &action) const
        {
            size_t hashName = std::hash<std::string>()(action._actionName);
            return hashName;
        }
    };

#pragma endregion

    using ActionCall = std::function<void(const ActionContext &)>;
    using ActionCallList = std::list<ActionCall>;

    Action(ActionType type, std::string actionName);

    ~Action();

    /**
     * @brief procesara los valores del sdl event limitando lo que sea necesario
     * @param ev SDL event that will be procesed
     */
    void processEvent(const SDL_Event &ev);

    /**
     * @brief actualiza los callbacks suscritos a esta escena si es necesario
     */
    void updateCalls();

    /**
     * @brief aniade una funcion a la lista de callbacks
     * @param iterador a la lista de funciones asociadas se recomienda conservar iterador para
     * liberar la funcion asociada a la accion
     */
    ActionCallList::iterator suscribe(ActionCall call);

    /**
     * @brief libera la funcion a la lista de callbacks
     * @param call
     */
    void unsuscribe(vdk_input::Action::ActionCallList::iterator);

private:
    void processKeyboardEv(SDL_KeyboardEvent &ev);

    void processMouseButtonEv(SDL_MouseButtonEvent &ev);

    void processMouseMotion(SDL_MouseMotionEvent &ev);

    void processControllerButton(SDL_ControllerButtonEvent &ev);

    void processControllerAxis(SDL_ControllerAxisEvent &ev);

    /**
     * @brief inica si debe actualizar sus callbacks este frame
     */
    bool _toUpdate;

    /**
     * @brief indica si la accion especificada esta activa o no
     */
    bool _active;

    /**
     * @brief funciones asociadas a la actualizacion de esta accion
     */
    ActionCallList _suscribedFunctions;

    /**
     * @brief Nombre que identifia a la accion
     */
    std::string _actionName;

    /**
     * @brief margen a partir del cual se comienza a detectar el movimiento de un stick
     */
    Sint16 _deadzone = 3000;

    /**
     * @brief estado actual de la accion
     */
    ActionContext _status;
};
} // namespace vdk_input

#endif
