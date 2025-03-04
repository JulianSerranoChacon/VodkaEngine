# VodkaEngine
[Documentación del código](https://proyecto3-fdi-ucm.github.io/2425-Grupo03-VodkaEngine/)
# Arquitectura

El motor se compone de varios módulos (*dll implicitas*), el motor carga la *.dll* dodne está el código del juego. Cada módulo se encargará de una apratado referente a la ejecución del juego o contendrán código auxiliar para falilitar el desarrollo a los programadores del motor. Los módulos con relación directa al juego son: **Render, Sonido, Física, Input, UI o Scripts.** Además de los módulos antes mencionados habrá otros módulos que sirvan de apoyo para el desarrollo y la estructuración del código como son: **EC, Utils o Test**.

## Estructura de la solución

- raiz
  - bats
  - build
    - assets
  - dependencies
    - (Nombre de la libreria)
      - (Carpeta al repositorio del codigo fuente)
  - lib 
    - (Nombre de cada módulo)
  - projects
    - (Nombre de cada módulo) 
  - src
    - include
      - (Nombre de cada módulo)
    - cpp
      - (Nombre de cada módulo)
  - tmp
    - (Nombre de cada módulo)
      - (Plataforma)
        - (Configuraición)
 

Cada punto representa un directorio, si está entre parentesis se debe interpretar como una macro ya que siguen un patrón.

## Estructura de los módulos

 Todos los módulos que tengan dependencias en una librería externa tendrán una clase wrapper, que facilitará el cambio de una librería a otra distinta esto hace que el motor sea escalable en un futuro hasta cierto punto y además de así poder garantizar ciertos invariantes en el comportamiento de los métodos de los wrappers de las librerías.

### Render 📷

Este módulo se encargará de gestionar tanto la **ventana** como de gestionar el pintado de los **modelos 3D y Texturas** que necesite el juego, así como también del procesado de la imagen (**shaders**).

### Input 🎮

Este módulo se encargará de gestionar la entrada para la interacción en los juegos. Idealmente este módulo permitirá crear eventos que lanzarán funciones asociadas, se podrá leer la entrada tanto de teclado como de ratón como (idealmente) de mando.

#### Diseño del módulo
El modulo se compondrá de varias clases: Input Manager, Action, ActionMap.
La clase **`InputManager`** se encargará de captar los eventos de SDL através de `SDL_PollEvents` para comprobar si deben ser procesados através del **`ActionMap`** o se delegará su procesado a otro módulo como sucedería en el caso de un **evento de ventana**. El **`ActionMap`** relacionará los botones con las **`Action`** através de varios mapas, que varían según el tipo de interaccion (botones del ratón, botones del mando, teclas, etc.).

Las **`Action`** se encargan de conservar el estado del input del que van a informar, existen 3 modalidades de informacion **BUTTON**, **VALUE** y **AXIS**:
- **BUTTON**: indica si el input está "pulsado" 
- **VALUE**: la action tomará un valor entre 0 y 1 para informar del estado
- **AXIS**: pensado para procesar los sticks de un mando

La clase **`Action`** contiene tambien una esctructura especial para el estado del raton que se actualiza en su movimiento y en las pulsaciones de sus botones

Tras haber consumido todos los eventos que ha captado `SDL_PollEvents` indicará as **`Action`** que actualicen su estado a las **`ActionCall`** asociadas y que estén marcadas como pendientes de actualizar


```mermaid
sequenceDiagram
    SDL_Poll-->>ActionMap: SDL_Event, Binding
    ActionMap-->>Action: Event Data
    Action-->>ActionCall: ActionContext


```

### Física 🚀

Este módulo gestionará la **simulación** en caso de que un juego lo requiera y hará la gestión de **colisiones** y enviará mensajes en caso de estas últimas.

### EC 👾

Sobre este módulo se fundamenta el paradigma sobre el que se desarrollarán los juegos, cada objeto de la escena será una **entidad** a la cual se le atribuirán propieades através de **componentes**. Se dispondrá de una serie de **componentes** básicos que facilitarán la labor del desarrollador y servirán de interfaz de cara a interacturar con partes de los módulos del motor. El resto de componentes que se quieran crear se harán usando LUA como lenguaje de scripting.

### UI 📲

Este módulo se encarga del renderizado y gestión de eventos del HUI cosas como botones y texto en pantalla son competencia de este módulo.

### Sonido 🎧

Este módulo se encagará de gestionar todo lo referente al sonido, tanto su emisión como la forma en la que lo recibe el jugador. Además, gestionará la presencia de los recursos de audio en memoria pudiendo descartarlos si es necesario.

### Cargador de escenas

Este módulo procesará los ficheros de escena (representados en formato LUA) y con su información generará los niveles con todas sus entidades y compoenentes correspondientes.

### Scripting 📜

Para poder facilitar el uso del motor a otros usuarios este motor dará soporte para que se puedan desarrollar juegos usando el lenguaje de alto nivel LUA.

### Utils 🔨

Dentro de este módulo se generarán clases y métdos para el apyo del desarrollo como un metodo para generar trazas de debug y clasas abstractas como una clase singletone si fuera necesario.

### Main 💡

Módulo donde se ejecuta el bucle principal del motor. Además de ser el módulo desde donde se inicializan y se desactivan el resto.

El bucle del motor llamará a las actualizaciones de los módulos pertinentes estos son: **Físicas, Render, EC, Input y UI**.

## Tabla de dependencias con librerías externas

| Módulo       | Librería                                                                 |
| ------------- | ------------------------------------------------------------------------- |
| Render 📷     | OOgre3D                                                                   |
| Input 🎮      | SDL2 (2.30.12)                                                                      |
| Física 🚀   | Phsyx                                                                     |
| Sonido 🎧    | FMOD                                                                      |
| Scripting 📜 | LUABridge, LUA                                                            |
| UI 📲        | SDL2                                                                      |
| Test          | (Este móudlo es para pruebas antes de que haya soluciones de los juegos) |
| SceneLoader   | LUA                                                                       |
| EC 👾        | -                                                                         |
| Utils 🔨     | -                                                                         |
| Main 💡      | -                                                                         |

Este documneto se irá rellenando según se vallan estrucutrando los más módulos
