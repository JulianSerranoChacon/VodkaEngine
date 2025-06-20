#pragma once
#ifndef ACTION_H
#define ACTION_H

// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include <SDL_events.h>
#include <functional>
#include <list>
#include <string>
#include <variant>


namespace vdk_input
{

class InputManager;
class ActionMap;

/**
 * @brief Clase que almacena el concepto accion
 * 
 * Una accion relaciona una serie de inputs (Esto se hara mediante uno o varios hashmaps) con una
 * serie de callbacks que seran notificados cuando un input cambie su estado
 */
class Action
{
    friend ActionMap;

public:
    /**
     * @brief Forma en la que se procesaran los eventos pasados por SDL
     *
     */
    enum class eActionType {
        /**
         * @brief  solo detecta el estado pulsado o no pulsado
         */
        BUTTON,
        /**
         * @brief asocia un valor numerico entre 0 y 1 en funcion del input entrante
         */
        VALUE,
        /**
         * @brief acutializa la informacion segun ejes x e y
         */
        AXIS
    };

    /**
     * @brief Scruct que contiene datos pertinentes de la informacion del raton
     */
    struct MouseStatus
    {
        /**
         * @brief Posicion del raton en la ventana en el eje X
         */
        float x = 0.0f;

        /**
         * @brief Posicion del raton en la ventana en el eje Y
         */
        float y = 0.0f;

        /**
         * @brief Movimiento del raton en la ventana en el eje X
         */
        float relX = 0.0f;

        /**
         * @brief Movimiento del raton en la ventana en el eje Y
         */
        float relY = 0.0f;
    };

    /**
     * @brief Struct que representa el estado de un joystick
     */
    struct StickStatus
    {
        float x=0.0f;
        float y=0.0f;
    };

    /**
     * @brief Representacion de las teclas que se usaran como un stick
     */
    struct KeyAxis
    {
        SDL_Scancode up = SDL_Scancode::SDL_NUM_SCANCODES;
        SDL_Scancode down = SDL_Scancode::SDL_NUM_SCANCODES;
        SDL_Scancode left = SDL_Scancode::SDL_NUM_SCANCODES;
        SDL_Scancode right = SDL_Scancode::SDL_NUM_SCANCODES;
    };

    /**
     * @brief Contiene la informacion que se le pasara a las funciones que esten asociadas a la
     * accion
     * 
     * Para acceder a estos datos de pressed, value o stick es necesario emplear `std::get<bool>(context.pressed)'
     */
    struct ActionContext
    {

        /**
         * @brief Tipo de procesado que va a tener la accion
         */
        eActionType type = eActionType::BUTTON;

        std::variant<bool, float, StickStatus>
            /**
             * @brief indica el estado presionado de la accion
             */
            pressed,
            /**
             * @brief indica un valor entre 0 y 1
             */
            value, 
            /**
             * @brief indica los datos de un stick
             */
            stick;

        /**
         * @brief datos del estado actual del raton
         */
        MouseStatus mouse;
    };

#pragma region cuestiones para uso de hashmap

    /**
     * @brief operador de igualdad
     * 
     * Se entiende que dos acciones son iguales si tienen el mismo nombre
     */
    bool operator==(const Action &action) const { return _actionName == action._actionName; }

    /**
     * @brief Estructura necesaria para poder emplear tipos como el diccionario con la clase Action
     */
    struct HashFunction
    {
        size_t operator()(const Action &action) const
        {
            size_t hashName = std::hash<std::string>()(action._actionName);
            return hashName;
        }
    };

#pragma endregion
    /**
     * @brief Tipo de funciones que se llamaran al actualizar la accion precisan de un ActionContext
     */
    using ActionCall = std::function<void(const ActionContext &)>;
    /**
     * @brief Lista de ActionCall
     */
    using ActionCallList = std::list<std::pair<ActionCall,void*>>;

    Action(eActionType type, std::string actionName);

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
     * @brief anyade una funcion a la lista de callbacks
     * @param call Encapsulacion de la funcion a enlazar
     */
    VDK_API void suscribe(ActionCall call,void* ins);

    /**
     * @brief Elimina una funcion de la lista de callbacks
     * @param call Encapsulacion de la funcion
     */
    VDK_API void unsuscribe(ActionCall call, void* ins);

    VDK_API void unsuscribeAll();

    /**
     * @brief Determina las teclas que se usaran para procesar el teclado como si fuera un joystick2D
     * @param up 
     * @param down 
     * @param left 
     * @param right 
     * @note Esta funcion es util si la accion se procesa como AXIS y tiene enlazadas las teclas que se van a usar en el ActionMap donde este
     */
    VDK_API void setKeyAxis(SDL_Scancode up, SDL_Scancode down, SDL_Scancode left, SDL_Scancode right);

private:
    void processKeyboardEv(SDL_KeyboardEvent &ev);

    void processMouseButtonEv(SDL_MouseButtonEvent &ev);

    void processMouseMotion(SDL_MouseMotionEvent &ev);

    void processControllerButton(SDL_ControllerButtonEvent &ev);

    void processControllerAxis(SDL_ControllerAxisEvent &ev);

    bool isTheSameFunction(ActionCallList::iterator it, ActionCall call, void* ins);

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
    Sint16 _deadzone = 8000;

    StickStatus _lastStickaStatus;

    /**
     * @brief estado actual de la accion
     */
    ActionContext _status;


    KeyAxis _keyAxis;

    friend vdk_input::InputManager;
};
} // namespace vdk_input

#endif
