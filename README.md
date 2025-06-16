# VodkaEngine

Antes de proceder con cualquiera de los siguientes pasos se recomienda **encarecidamente** primero **leer este documento por completo**, el documento de `Pipeline_Contenido.md` (ubicado en la carpeta /docs) y la [documentación del código](https://proyecto3-fdi-ucm.github.io/2425-Grupo03-VodkaEngine/).

# Setup del motor

## Requisitos

- Es necesario tener el SDK Windows 10 10.0.22621.0, Visual Studio 2022 y cmake versión 3.31.5.
- El repositorio debe encontrarse en una ruta de archivos sin espacios.

## Primeros pasos

Para usar el motor por si mismo, tras descargar el repositorio para compilar las dependencias del motor se debe ejecutar al archivo .bat correspondiente a la configuración que se vaya a usar del motor (`compilarDependenciasDebug.bat` o `compilarDependenciasRelease.bat`, ubicados en la ruta `\VodkaEngine\bats`) mediante la **consola de desarrollador de Visual Studio y ubicándote en el directorio en el que se encuentran dichos .bat** .
Después de esto se debe **establecer el directorio de trabajo** del proyecto `VDK_Main` de la solución del motor **al directorio donde se genere el ejecutable del motor**.


En el caso de cualquiera de los dos juegos, tras descargar el repositorio del juego se debe abrir la solución del juego y compilarla en la configuración deseada (Debug o Release), lo que compilará el motor y sus dependencias automáticamente al ser la primera vez que se compila dicha solución.

Si desde el repositorio de uno de los juegos se quiere ejecutar el motor de forma individual desde Visual Studio también se debe **establecer el directorio de trabajo** del proyecto `VDK_Main` de la solución del motor **al directorio donde se genere el ejecutable del motor**.

# Arquitectura

El motor se compone de varios módulos (*dll implicitas*), 
el motor carga la *.dll* donde está el código del juego. 
Cada módulo se encargará de un apartado referente a la ejecución del
juego o contendrán código auxiliar para facilitar el desarrollo
 a los programadores del motor. Los módulos con relación directa al juego son: **Render, Sonido, Física, Input, UI**, entre otros. Además de los módulos antes mencionados habrá otros módulos que sirvan de apoyo para el desarrollo y la estructuración del código como son: **EC, Utils o Test**.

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
        - (Configuración)
 

Cada punto representa un directorio, si está entre parentesis se debe interpretar como una macro ya que siguen un patrón.

## Estructura de los módulos

 Todos los módulos que tengan dependencias en una librería externa tendrán una clase wrapper, que facilitará el cambio de una librería a otra distinta esto hace que el motor sea escalable en un futuro hasta cierto punto y además de así poder garantizar ciertos invariantes en el comportamiento de los métodos de los wrappers de las librerías.

---

### Render 📷

Este módulo se encargará de gestionar tanto la **ventana** como de gestionar el pintado de los **modelos 3D y Texturas** que necesite el juego, así como también del procesado de la imagen (**shaders**).

Para el correcto funcionamiento de este módulo, se necesetirán los archivos resources.cfg y plugins.cfg. El resources.cfg debe estar localizado en la carpeta assets, dentro de la carpeta build, y debe contener las siguientes entradas:

[General]
FileSystem=../build/OgreMainAssets
FileSystem=../build/RTShaderLib

Ambas carpetas corresponden a las carpetas encontradas en ogre/src/Media/Main y ogre/src/Media/RTShaderLib respectivamente, y deberán encontrarse dentro de la carpeta build, al lado de la carpeta assets. 

El plugins.cfg debe estar también incluido en la carpeta assets, y contener las sigueintes entradas:
PluginFolder=../

Plugin=RenderSystem_Direct3D11
Plugin=RenderSystem_GL3Plus
Plugin=Plugin_OctreeSceneManager
Plugin=Codec_STBI

Este módulo generará la carpeta tmp. Esta carpeta y todo su contenido puede borrarse sin ninguna clase de problema fuera de la ejecución del juego. En esta carpeta se guardan todos los shaders generados para objetos que no los tengan asignados.


#### Diseño del módulo
La clase principal de este módulo es **`RenderManager`**, que es un singleton. Esta clase se encarga de guardar el sceneManager, esencial para crear cualquier objeto renderizable, y de renderizar en pantalla. Adicionalmente, existen las clases **RenderObject**, **LightComponent** y **cameraComponent**, que son cada uno un wrapper. 

Los siguientes componentes son definidos en el módulo y el namespace vdk_basic_components, pero son explicados aqui por su relevancia:

El **`RenderObject`** permite crear un objeto renderizable a partir del nombre de su malla. Será necesario para crear este objeto la existencia de un objeto transform, para poder actualizar la posción, rotación y escala del objeto en cada frame. Este objeto tiene los métodos play y pause animation, para reproducir o pausar animaciones. Adicionalmente, se podrán crear animaciones, a través del struct **keyframe**, setteando valores de posición, escala, rotación y tiempo. Cabe destacar que las actualizaciones de posición, rotación y escala de los keyframes NO influirá a la posición, rotación y escala real del objeto: será solo un efecto visual, y ningun otro componente será afectado.

**`LightComponent`** permite crear luces de manera igual de sencilla. Adicionalmente, al ser un componente, puede atacharse a un gameObject que ya tenga render, haciéndolo brillar. 

**`cameraComponent`** es un componente especialmente importante, pues es la cámara desde la que se renderizará la escena. Se pueden tener varios componentes cámara, pero si están activos al mismo tiempo se superpondrá todo lo que rendericen, ocupando toda la pantalla. Se le puede añadir un color de fondo a partir de tres valores RGB 0-1. La gestión del tamaño y orden del viewport no son parametrizables.

A través del RenderManager se podrán acceder a métodos para convertir entre vectores y quaterniones de Ogre y vektores y katerniones. También se podrá acceder a setAmbientLight y setSkyPlane, para añadir ambiente a la escena.

---

### UI 📲

Este módulo se encarga del renderizado y gestión de eventos del HUI cosas como botones y texto en pantalla son competencia de este módulo.

---

### Window

Módulo encargado de gestionar la ventana. Este modulo actua de puente entre la ventana generada por SDL y la ventana que tiene Ogre. De esta forma se evita la dependencia de render con el modulo de Input en general. Además la clase `Window` procesa los eventos de redimension de ventana y movimiento de la ventana. 

---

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

##### Flujo de datos del Input
```mermaid
sequenceDiagram
    SDL_Poll-->>ActionMap: SDL_Event, Binding
    ActionMap-->>Action: Event Data
    Action-->>ActionCall: ActionContext


```
---
### Física 🚀

Este módulo gestionará la **simulación** en caso de que un juego lo requiera y hará la gestión de **colisiones**.
El modulo estará formado por tres clases principales `PhysicsManager` , `Rigidbody` y `Collider`.

- `PhysicsManager`, un singleton que se encarga de la gestión (añadir objetos, eliminarlos, actualizarlos, etc) de escenas de Physx y de sus simulaciones físicas, con soporte para tener varias escenas. Se encarga de recibir en primera instancia los eventos de colision detectados por **Physx** como son ``onCollide`` y ``onTrigger``  como se explica en la sección [Gestión de colisiones](#gestión-de-colisiones). También contiene un wrapper de los raycasts de Physx, más información al respecto en la sección [Raycast](#raycast) 
- La clase `Rigidbody` es un wrapper de los propios rigidbodies de **Physx**, permitiendo al usuario manipularlos mediante la aplicación de fuerzas, los cambios de velocidades, etc. Cabe destacar que no permite manipular de forma directa la posición del RigidBody en la simulación ya que eso se hará de forma automatica atraves del collider antes de cada paso de siulación.
- La clase `Collider` se encargará de mantener la cohesion entre simulación física y lógica de juego, además de estar encargada de comunicar a los componentes de su objeto cuando se detecten colisiones con su objeto.

#### Gestión de colisiones
Las colisiones en el motor van a basarse en una cadena de responsabilidad donde en cada fase se obtendrá todos los datos necesarios para procesar la colisión.
##### Capas de colisiones
Para la gestión de las capas de colisiones se utilizan máscaras de 32 bits en las que cada bit representa una capa, con el bit más a la izquierda siendo la capa 31 y el de más a la derecha la capa 0. Estas máscaras se almacenan en una matriz de 32x32 y para modificarlas se modifica un archivo .txt (collisionLayers.txt) que se especifica en el .cfg de configuración del motor. El formato del archivo de capas funciona mediante etiquetas y es el siguiente:
- "DEFAULT: n": Esta etiqueta sirve para especificar el valor por defecto de todas las capas, con n pudiendo tener los valores 0 o 1, para que por defecto ninguna capa colisione con ninguna (ni siquiera consigo misma, lo que sería necesario añadir manualmente usando una operación de capas,  descritas más adelante) o  para que colisione con todas las demás.
- "EXCEPTIONS:": Esta etiqueta sirve para hacer operaciones entre capas. Las siguientes líneas a esta etiqueta tienen el formato "n op m", con "n" y "m" siendo índices de capas (dento del rango 0-31) y "op" siendo un código de operación (con "+" sirviendo para añadir colisión entre las capas n y m y "-" sirviendo para quitarla).
Por ejemplo, para crear un archivo en el que solo las capas 0 y 7 tienen colisión cada una consigo misma y con la otra capa, el formato del archivo sería el siguiente (con las operaciones entre capas pudiendo estar en cualquier orden):
```
DEFAULT: 0
EXCEPTIONS:
0 + 0
0 + 7
7 + 7
```
Y la matriz de colisiones quedando (los puntos son solo para contar los bits más facilmente):
```
0: 0000.0000.0000.0000.0000.0000.1000.0001
1: 0000.0000.0000.0000.0000.0000.0000.0000
2: 0000.0000.0000.0000.0000.0000.0000.0000
.
.
7: 0000.0000.0000.0000.0000.0000.1000.0001
.
.
.
31: 0000.0000.0000.0000.0000.0000.0000.0000
```

Cuando Physx detecte una colisión, la pareja de objetos que han colisionado pasará por un filtro personalizado en el que se comprobará si los objetos están en dos capas que pueden colisionar aplicando operaciones a nivel de bits sobre las máscaras y devolviendo las flags de Physx correspondientes que necesita el proceso de gestión de colisiones.
Después el ``PhysicsManager`` recibirá la pareja de objetos que han colisionado y se generará un paquete de datos que se colocará en una cola de datos de colisión, este paquete contiene los integrantes de la colisión, las velocidades angular y lineal de uno de los objetos y el identificador de la escena donde ha sucedido la colisión. 

Una vez realizada la simualción física se procesarán las colisiones que estén en la cola de colisiones. Para ello el ``EngineCore`` obtendrá la cola de colisiones e irá notificando al collider que haga falta en cada escena de que tiene que procesar una colisión. Cuando un collider recibe los datos de la colision los convierte en un objeto **Collision** que contiene las _velocidades lineal y angular_ del objeto con el que colisiona, el ``RigidBody``, el ``Transform`` y el ``GameObject`` entrante de la colisión.

```mermaid
sequenceDiagram
    Physx-->>PhysicsManager: pairHeader,pairs
    PhysicsManager -->>PhysicsManager: CollisionData
    PhysicsManager-->>Collider: CollisionData
    Collider-->>On__Enter/Exit: Collision

```
#### Raycast
El ``PhysicsManager`` se encarga también de gestionar los Raycasts mediante un wrapper, permitiendo lanzarlos en cualquier escena de simulación física sobre cualquier capa y devolviendo un struct de datos llamado ``RaycastHitData``.

---

### Sonido 🎧

Este módulo se encagará de gestionar todo lo referente al sonido, tanto su emisión como la forma en la que lo recibe el jugador. Además, gestionará la presencia de los recursos de audio en memoria pudiendo descartarlos si es necesario.

---

### EC 👾

Sobre este módulo se fundamenta el paradigma sobre el que se
desarrollarán los juegos, cada objeto de la escena será una
**entidad** a la cual se le atribuirán propieades através de
**componentes**. Se dispondrá de una serie de **componentes**
básicos que facilitarán la labor del desarrollador y servirán
de interfaz de cara a interacturar con partes de 
los módulos del motor. El resto de componentes que 
se quieran crear se harán heredando de la clase `Component` en 
c++.

Las escenas, por su parte , son contenedores de GameObjects y de Componentes, y se gestionan desde el EngineCore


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

Tanto la clase GameObject como la clase Component heredan de una clase VDK_Object, la cual tiene entre otras cosas el UID de los objetos, necesario para la gestion interna de dichos objetos.

La clase Component, implementa una clase wrapper para referencias a VDK_Objects, con el objetivo de permitir la clonacion de objetos durante runTime, copiando su estado y reasignando automaticamente las referencias a otros VDK_Objects, dependiendo de si son internas o externas

En este modulo también se implementa el componente Transform, ya que es necesario para algunas operaciones sobre la gestión de la jerarquia de objetos



---

### Basic Components
Este módulo contiene los componentes básicos que puedes agregar a tu game object, excluyendo el Transform.
Está formado por la clase `BasicComponentsMain`, encargada de registrar los componentes básicos, la clase `BasicComponentsDefs`, que contiene algunas definiciones que pueden necesitar los componentes, y por los siguientes componentes (cada uno con su propia página dedicada en la [documentación del código](https://proyecto3-fdi-ucm.github.io/2425-Grupo03-VodkaEngine/)):

- [AudioListener](https://proyecto3-fdi-ucm.github.io/2425-Grupo03-VodkaEngine/dc/d22/classvdk__basic__components_1_1AudioListener.html)
- [ButtonComponent](https://proyecto3-fdi-ucm.github.io/2425-Grupo03-VodkaEngine/d7/d88/classvdk__basic__components_1_1ButtonComponent.html)
- [CameraComponent](https://proyecto3-fdi-ucm.github.io/2425-Grupo03-VodkaEngine/db/d27/classvdk__basic__components_1_1CameraComponent.html)
- [Collider](https://proyecto3-fdi-ucm.github.io/2425-Grupo03-VodkaEngine/db/dde/classvdk__physics_1_1Collider.html)
- [ImageComponent](https://proyecto3-fdi-ucm.github.io/2425-Grupo03-VodkaEngine/d4/d60/classvdk__basic__components_1_1ImageComponent.html)
- [LightComponent](https://proyecto3-fdi-ucm.github.io/2425-Grupo03-VodkaEngine/d7/db6/classvdk__basic__components_1_1LightComponent.html)
- [RenderObject](https://proyecto3-fdi-ucm.github.io/2425-Grupo03-VodkaEngine/df/dd6/classvdk__basic__components_1_1RenderObject.html)
- [RigidBody](https://proyecto3-fdi-ucm.github.io/2425-Grupo03-VodkaEngine/d9/da3/classvdk__physics_1_1RigidBody.html)
- [SliderComponent](https://proyecto3-fdi-ucm.github.io/2425-Grupo03-VodkaEngine/d8/db8/classvdk__basic__components_1_1SliderComponent.html)
- [SoundEmitter](https://proyecto3-fdi-ucm.github.io/2425-Grupo03-VodkaEngine/d1/da1/classvdk__basic__components_1_1SoundEmitter.html)
- [TextComponent](https://proyecto3-fdi-ucm.github.io/2425-Grupo03-VodkaEngine/d2/d33/classvdk__basic__components_1_1TextComponent.html)

---

### Cargador de escenas

Este módulo procesa los ficheros de escena (representados en formato LUA) y con su información genera los niveles con todas sus entidades y componentes correspondientes.

#### Formato fichero LUA


```LUA 

Scene = {

    GameObjects = {

        {

            name = "GameObjectX",
            isActive = true,
            id = 0, --Identificador unico entidad
    
            Components = {
    
                {
    
                    className = "class vdk_EC::MyComponent",
                    isEnable = true,
                    id = 0, --Identificador unico componente
    
                    initializationVariables = {
    
                        {name = "velocity", value = 22.432, type0 = "float" },
                        {name = "name", value = "nombreCosa", type0 = "string"},
                        {name = "isReady", value = false, type0 = "bool"},
                        {name = "jumpForce", value = 3, type0 = "int"},
                        {name = "position", value = {12, 45, 67}, type0 = "vector", type1 = "int"},
                        {name = "test", value = {{4, 6, 7}, {5, 7}, {67}}, type0 = "vector", type1 = "vector", type2 = "int"},
                        {name = "mapTest", value = {{name = "As", value = 7}, {name = "Bs", value = 8}}, type0 = "map", type1 = "int"},
                        {name = "characteristics", value = { {name = "high", value = 5, type0 = "int"},{name = "armPosition", value = {4, 6, 7}, type0 = "vector", type1 = "int"}}, type0 = "struct"}
    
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
- SceneCreator se encarga de crear instancias vacias de los elementos de la escena y luego de inicializarlos mediante el uso de los datos que recibe del serializador.


#### Scripting 📜

En los .lua de las escenas , es posible especificar una tabla "Scripts" en la cual, añadir las rutas a los scripts que se quieran ejecutar en el momento de carga de la escena. El objetivo de estos scrips es principalmente agregar entradas a la tabla de  GameObjects de la escena, generando procedimentalmente objetos. El motor no expone ninguna funcion de c++ a lua.


---

### Utils 🔨

Dentro de este módulo se generarán clases y métodos para el apoyo del desarrollador. Sus clases principales son vdk_time, Vektor y Katernion.

**`vdk_time`** guarda tanto el deltaTime como el fixedDeltaTime y el timeScale, con metodos publicos para su acceso y gestion.

vektor es un vector de tres dimensiones, pensado para poder usar un formato uniforme entre los módulos de Render, Sonido, Físicas y UI. Cada módulo tiene sus propios métodos para transformar de Vektor a el formato correspondiente. 


Katernion, por su parte, es un quaternión pensado para lo mismo que vektor. 

---

### Debug

Módulo usado para facilitar la vida de los desarrolladores a la hora de hacer debugs lanzando `logs`, `warnings` y `errores` a través de la consola y permitiendo añadir información extra a estos mensajes como el archivo y la línea donde se lanzan, además de poder personalizarlos con colores.

---

### Main 💡

Módulo donde se ejecuta el bucle principal del motor, es el punto de entrada del .exe del motor, y el unico modulo que no es una dll, lo unico que contiene es la clase EngineLauncher, la cual se encarga de crear y lanzar el motor y mostrar la ventana de error en caso de errores. 

Este módulo al ser un .exe no puede exportar ninguna clase ni funcionalidad al usuario, por ello es lo mas sencillo posible.

Usamos la clase EngineLauncher, para "esconder" las funciones de gestion del bucle de juego al usuario, para que no las pueda llamar por error.

---

### Core

Modulo que se encarga de la gestion completa del bucle principal del juego , actualizacion de entidades, actualizacion del resto de modulos, gestion de destruccion de escenas y entidades...
Depende de todos los modulos de tecnologia y del modulo de componentes basicos

Lo componen la clase EngineCore y SceneManager


La clase EngineCore, es la que se encarga de todo el ciclo de ejecucion del motor, cargando el motor, los modulos, el juego y todo lo necesario para ejecutar. 

Se encarga tambien de la gestion de escenas, pudiendo distinguir entre precarga y activacion de escena, uso de varias escenas simultaneamente, y con una escena persistente que no se elimina hasta el cierre del motor. Llama a la actualizacion de todas las escenas y todos sus componentes. 


Tambien se encarga de toda la gestion de memoria, eliminando objetos, escenas, actualizando listas, y llamando a la limpieza de los distintos modulos cuando es necesario.

Al encargarse del bucle principal, tambien se encarga de gestionar el deltaTime y fixedDeltaTime.

La clase SceneManager es una clase que expone varias funciones de gestion de escenas y cambios de objetos entre escenas al usuario.


---

### GameTest

Módulo completamente separado del resto que actúa exactamente igual que un juego para testeos rápidos desde el repositorio del motor. Se compila aparte del motor al ser igual que un juego.

El objetivo del modulo es facilitar el desarrollo a los desarrolladores del motor. 

## Editor

Para la creacion de escenas de cualquier juego creado mediante VodkaEngine se hara uso de Unity junto a un plugin desarrollado por el equipo. La version de Unity debera ser la 2022.3 y posteriores para asegurar un funcionamiento completamente correcto del plugin, no obstante este se puede usar en versiones anteriores bajo el propio riesgo del usuario.

El plugin consta de scripts para las distintas funciones:
- Scripts que representan los distintos componentes creados ya en el propio motor
- Scripts que permiten una representacion visual de los componentes del motor en el propio editor de Unity
- Scripts de clases abstractos que facilitan la creacion de nuevos componentes por los usuarios.
- Un ejemplo de componente para los propios usuarios.
- Scripts encargados de almacenar la informacion.

Como se puede apreciar el plugin es una herramienta para facilitar el guardado y montado de escenas, pudiendo ser usado en multiples versiones pero sin necesidad de ser obligatorio para la creacion de escenas. Es por esto último que los usuarios en el momento de crear componentes deberan crearlos y registrarlos en la solucion de su juego, declarandolos unicamente en el editor de unity para poder reusarlos en distintos GameObjects con mayor facilidad.


## Software necesario

SDK Windows 10 10.0.22621.0
cmake 3.31.5

## Tabla de dependencias con librerías externas

| Módulo       | Librería          |   Versión                                               |
| ------------- | -----------------|------------------------------------------------------- |
| Render 📷     | OOgre3D          |          v14.3.4                                               |
| Input 🎮      | SDL2   |               2.30.12-Release                                                        |
| Física 🚀   | Physx              |                     5.5.1                                  |
| Sonido 🎧    | FMOD              |  2.03.06                                                      |
| Scripting 📜 | LUABridge, LUA    |                                                        |
| UI 📲        | OgreOverlay               |         Sorpresa                           |
| Test          | (Este módulo es para pruebas antes de que haya soluciones de los juegos) |      |
| SceneLoader   | LUA       |                                                                |
| EC 👾        | -         |                                                                |
| Utils 🔨     | -           |                                                              |
| Main 💡      | -          |                                                               |

Este documento se irá rellenando según se vayan estructurando los demás módulos
