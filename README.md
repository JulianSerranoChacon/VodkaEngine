# VodkaEngine
[Documentación del código](https://proyecto3-fdi-ucm.github.io/2425-Grupo03-VodkaEngine/)
# Arquitectura

El motor se compone de varios módulos (*dll implicitas*), 
el motor carga la *.dll* donde está el código del juego. 
Cada módulo se encargará de un apartado referente a la ejecución del
juego o contendrán código auxiliar para facilitar el desarrollo
 a los programadores del motor. Los módulos con relación directa al juego son: **Render, Sonido, Física, Input, UI o Scripts.** Además de los módulos antes mencionados habrá otros módulos que sirvan de apoyo para el desarrollo y la estructuración del código como son: **EC, Utils o Test**.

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
El modulo estará formado por dos clases principales **PhysicsManager** y **Rigidbody**.
La clase **PhysicsManager**, un singleton que se encarga de la gestión (añadir objetos, eliminarlos, actualizarlos, etc) de escenas de Physx y de sus simulaciones físicas, con soporte para tener varias escenas.
La clase **Rigidbody** es un wrapper de los propios rigidbodies de Physx, permitiendo al usuario manipularlos mediante la aplicación de fuerzas, los cambios de velocidades, etc.
La clase **Collider** encargada de lanzar eventos cuando se detecten colisiones y con colliders de diferentes formas. 

### EC 👾

Sobre este módulo se fundamenta el paradigma sobre el que se
desarrollarán los juegos, cada objeto de la escena será una
**entidad** a la cual se le atribuirán propieades através de
**componentes**. Se dispondrá de una serie de **componentes**
básicos que facilitarán la labor del desarrollador y servirán
de interfaz de cara a interacturar con partes de 
los módulos del motor. El resto de componentes que 
se quieran crear se harán heredando de la clase `Component` en 
c++ y también se podra usar LUA como lenguaje de scripting.

#### Detalles del modulo

La actualizacion de los componentes se hara 
**recorriendo directamente los componentes** (en lugar de recorrer las entidades y despues los componentes), por lo tanto la escena tendrá los **componentes agrupados en listas segun su tipo** (update,render,physics,UI...).

Los componentes tienen **2 metodos de inicializacion** (`awake` y `start`) que se llaman inmediatamente al crear el componentes

Los componentes tienen **1 metodo de destruccion** (`onDestroy`) que se llama inmediatamente al destruir el componente

Los componentes tienen **metodos de activacion y desactivacion** (`onEnable`/`onDisable`) que se llaman cada vez que los componentes cambian su estado de activacion

Los componentes tienen **3 metodos de actualizacion** 
(`update`,`lateUpdate`,`fixedUpdate`) 
que se llaman constantemente en el bucle principal de juego 
si el componente esta activado. `Update` y `lateUpdate` son llamados todos los frames
mientras que fixedUpdate es llamado cada una cantidad fija de tiempo 
(FIXED_DELTA_TIME)

La clase component hereda de `Serializable`, una interfaz que implementa un metodo de inicializacion 
para los datos serializados. Dicho metodo tendra que ser **programado por el usuario** para cada componente
y se llamara unicamente cuando se carga la escena. El metodo recibe un map(nombreVariable/`SerializedObject`) 
con los datos de inicializacion para cada variable

Los datos de inicializacion estan dentro de un objeto de la clase `SerializedObject`, 
la cual puede contener o un valor basico, o un map(nombreVariable/`SerializedObject`),
con el objetivo de poder serializar structs propios y acceder a ellos en cascada.


### UI 📲

Este módulo se encarga del renderizado y gestión de eventos del HUI cosas como botones y texto en pantalla son competencia de este módulo.

### Sonido 🎧

Este módulo se encagará de gestionar todo lo referente al sonido, tanto su emisión como la forma en la que lo recibe el jugador. Además, gestionará la presencia de los recursos de audio en memoria pudiendo descartarlos si es necesario.

### Scripting 📜

Para poder facilitar el uso del motor a otros usuarios este motor dará soporte para que se puedan desarrollar juegos usando el lenguaje de alto nivel LUA.

### Cargador de escenas

Este módulo procesará los ficheros de escena (representados en formato LUA) y con su información generará los niveles con todas sus entidades y componentes correspondientes.

#### Formato fichero LUA

Cabe destacar que este formato esta abierto a futuros cambios

``` LUA

Scene = { --tabla de la escena

    Entidades = { --tabla donde se almacenan las entidades

        E0 = { --cada entidad se define como E(N)

            name = "EntidadX", --nombre entidad
            isActive = true, --bool de entidad activa
            id = 0, --Identificador unico entidad
    
            Componentes = { --tabla que almacena los componentes
    
                C0 = { --cada componente se define como C(N), dicho index es propio por entidad
    
                    className = "MyComponent", --nombre del componente especifico (RigidBody, Transform...)
                    isEnable = true, --bool que indica si esta activo el componente
                    id = 0, --Identificador unico componente
    
                    variablesConstructor = { --variables de inicializacion del componente, las que deberian pasarse al init
    
                    --Formato: 
                      --name:nombre de la variable
                      --value:valor de la variable, puede ser una tabla de valores u otras tablas
                      --typeN:tipo de las variables en orden, por ejemplo un vector de enteros sera type0 vector y type1 int, asi con todos los tipos. Para tipos que puedan almacenar tipos distintos, se usara una notacion aun por establecer
                        float = {name = "velocity", value = 22.432, type0 = "float" },
                        string = {name = "name", value = "nombreCosa", type0 = "string"},
                        bool = {name = "isReady", value = false, type0 = "bool"},
                        int = {name = "jumpForce", value = 3, type0 = "int"},
                        vector = {name = "position", value = {12, 45, 67}, type0 = "vector", type1 = "int"},
                        vector2 = {name = "test", value = {{4, 6, 7}, {5, 7}, {67}}, type0 = "vector", type1 = "vector", type2 = "int"}
    
                    }
    
                }
    
            }
    
        }

    }
    

}

```

#### Especificaciones de las clases
1. SerializerLua:
- La clase serializerLua es la que se encarga de leer los ficheros lua y pasar la información con el formato de structs a SceneCreator.
- La clase va leyendo la información de escena->entidades->componentes para cada declaración.
- El casteo se hace de forma recursiva, teniendo un metodo interfaz que se usa para una primera llamada y luego el propio metodo recursivo. Este último recibira: 
  - Una tabla de informacion de variable. (var) 
  - Un index para saber que tipo castear (por si por ejemplo fuese un vector de ints seria tipo0 vector y tipo1 int). (typeIndex)
  - Otra tabla con los values a castear, esta para tipos basicos seria propiamente la var["values"], sin embargo, en casos como los structs esto cambiaria, debiendo ser los values mas especificos para cada variable del propio struct. (value)

2. SceneCreator
- SceneCreator se encarga de crear instancias vacias de los elementos de la escena y luego de inicializarlos mediante el uso de los datos que recibe del serializador y finalmente llamar a su awake, start y onEnable de cada entidad. 

### Utils 🔨

Dentro de este módulo se generarán clases y métdos para el apyo del desarrollo como un metodo para generar trazas de debug y clasas abstractas como una clase singletone si fuera necesario.

### Main 💡

Módulo donde se ejecuta el bucle principal del motor. Además de ser el módulo desde donde se inicializan y se desactivan el resto.

El bucle del motor llamará a las actualizaciones de los módulos pertinentes estos son: **Físicas, Render, EC, Input y UI**.

## Software necesario

SDK Windows 10 10.0.22621.0
cmake 3.31.5

## Tabla de dependencias con librerías externas

| Módulo       | Librería          |   Versión                                               |
| ------------- | -----------------|------------------------------------------------------- |
| Render 📷     | OOgre3D          |          v14.3.4                                               |
| Input 🎮      | SDL2   |               2.30.12-Release                                                        |
| Física 🚀   | Phsyx              |                                                       |
| Sonido 🎧    | FMOD              |  2.03.06                                                      |
| Scripting 📜 | LUABridge, LUA    |                                                        |
| UI 📲        | cegui               |         v0-8-7                           |
| Test          | (Este móudlo es para pruebas antes de que haya soluciones de los juegos) |      |
| SceneLoader   | LUA       |                                                                |
| EC 👾        | -         |                                                                |
| Utils 🔨     | -           |                                                              |
| Main 💡      | -          |                                                               |

Este documneto se irá rellenando según se vallan estrucutrando los más módulos
