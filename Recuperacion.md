# RECUPERACIÓN

## Corrección de los bats
1. __Respetar la plataforma como parámetro:__
    Hemos quitado la opción de concretar la plataforma, ya que en la compilación no se usaba. Esto se debe a incompatibilidades de plataformas distintas a x64 con algunos submódulos (concretamente Physx).
2. __Se vuelve al directorio original tras ejecutarse__
3. __No buscar vsDevCmd.bat:__
    Ya no se busca el _Developer Command Prompt Visual studio 2022_ al ejecutarse los bats: se cuenta con que el usuario los ejecuta desde ahí/su entorno cuenta con lo necesario para compilar.
4. __Mostrar la salida completa de las compilaciones:__
    La salida está unificada en una única ventana, y la compilación de dependencias se guarda en un archivo .log para tener un historial de su compilación.
5. __Separación de la compilación de motor y dependencias/submódulos:__
    La compilación del motor y dependencias/submódulos es separada: según los parámetros pasados al bat correspondiente se compilarán las dependencias/submódulos o no, además de poder actualizar el motor desde el mismo si así se desea (desde CompilarMotor.bat).
6.__Bat de compilacion de los juegos__
    Se ha añadido un .bat que sirve únicamente para compilar los juegos en la configuración deseada.
6. __Bat de setup en los repositorios de los juegos:__
    Se ha añadido un .bat que actualiza el submódulo del motor, compila las dependencias, compila el motor y compila el juego en la configuración que se desee para simplificar la primera bajada del repositorio.

## Corrección del desarrollo en los juegos:
1. __Evitar recompilar si no hay cambios:__ 
    Compilar el juego ya no implica compilar y actualizar el motor. Se ha delegado esa tarea inicial a un bat específico (realizado por David), que se ejecutará al inicio del desarrollo y más adelante si así se desea.
2. __Ocultar la ventana de consola en compilaciones release:__
    Desde el motor se detecta el tipo de compilación, escondiendo la ventana de consola dependiendo de si es _Debug_ o _Release_.

## Desregistro de lambdas eventos/observers
Añadido desregistro de todos los eventos de input que no tenian. Ahora en los juegos en el entryGamePoint se registra y desregistra todo el input.

## El juego a veces se cuelga o crashea sin razón
Era un bug con las killzone que hacen daño progresivo que al morir un enemigo en ellas petaba por una referencia nula, arreglado.

## Arreglar colisiones 
El movimiento de Wolfenspein no usaba el fixeddeltatime sino el deltatime, se ha ajustado a que lo use además de el tamaño de las paredes.

Además se ha implementado también la posibilidad de que los Rigidbodies ahora usen la detección de colisiones continua (CCD) en la simulación de Physx.

## Física demasiado irrealista
Ahora no derrapa el jugador y los enemigos al añadir más fricción.

## Calificar el uso de EngineCore::_running
Después de una investigación, se comprobó que la variable _running no estaba siendo utilizada, y por lo tanto se decidió eliminarla

## Crea distintos archivos de configuración según Debug o Release/Crear distintas dll para juegos release y debug
Dos tareas que una vez aplicadas resultaron estar muy relacionadas entre ambas. El proyecto ahora crea en la carpeta build un game_d.dll si se ejecuta en Debug, o un game_r.dll si se ejecuta en Release. Aunque este nombre puede ser cambiado configurando el proyecto en Visual Studio, y cambiando igualmente los ajustes en vdk_engine.cfg. Se hizo que el motor cree y cargue estos archivos automáticamente, dependiendo de la configuración

## Solucionar la pérdida de foco en Wolfespain
Configurado tanto el InputManager como el código de Wolfespain para que una vez te salgas del juego con ESC, haciendo volver a aparecer el ratón, que puedas posteriormente volver al estado inicial al respecto. Ahora, tanto pulsando de nuevo la tecla ESC como haciendo clic de nuevo a la pantalla, se recuperará el foco

## Implementación de unregisterComponent para evitar fugas al descargar la dll
ComponentFactory ahora tiene un método que deregistra todos los componentes, al que se llama antes de descargar las dll. Además, igual que previamente se debían registrar todos los componentes propios de los juegos con un método en GameEntryPoint, también se deberán quitar del registro en otro método unregisterComponents, el cual es llamado automáticamente

## Sobre convertir SceneManager en sigleton.

En el motor ya está puesto el SceneManager como singleton, y en las llamadas al SceneManager en el motor y en los juegos se llama a la instancia en vez de a la propia clase. Además de que los únicos métodos estáticos ahora son el init() y el getInstance(), principalmente.

## Sobre reescribir inir() de singeltons para que la instancia se configure desde dentro (initPriv()).

En las clases donde se configuran más cosas además de la instancia, como en PhysicsManager, UIManager, SoundManager o InputManager, se ha añadido un método privado donde se crea un puntero temporal de la clase y se configuran diversas cosas para cada clase. Y si falla algo, tira excepción, se borra el puntero de la clase donde se estaban configurando las cosas y la instancia no se inicializa, solo se inicializa la instancia si todo se configura bien.

## Sobre borrar la instancia si init() falla (por ejemplo en SDL_init()).

Este punto se solucionó mientras se hacía la corrección mencionada justo arriba. Si algo falla, la instancia no se inicializa y se queda en nullptr, pero si todo va bien, la instancia se inicializa.

## Sobre usar macros en registerComponents.

Tanto en el motor como en los juegos ahora se usan macros para registrar los componentes en el motor y hacerlo más legible. También se han usado macros para el unregisterComponents al haberse añadido dicha funcionalidad durante la extraordinaria.

## Sobre asegurarse de que al cerrar el juego se descargue la DLL del juego y después los componentes del motor.

Ahora cuando cierras el juego primero se quitan los registros de los componentes del juego, porque necesitamos de la DLL del juego, luego descargamos la DLL del juego, y ya al final se quita el registro de los componentes del motor y se cierra la factoría de los componentes, como se nos pedía.

## Sobre optimizar el cambio de escenas en el Wolfenspain porque tardaba mucho en cargar.

Además de la pantalla de carga que se ha añadido, hemos tenido que hacer cierta optimización en el juego. Al cargar la escena en activeScenes, lo que más tardaba era en ejecutar el awake de los componentes, principalmente por el RenderObject, que tardaba en cargar los modelos de los enemigos y armas al tener más polígonos, y también por la creación de muchas entidades en Ogre.

Como faltaba poco tiempo para implementar nuevos modelos para los enemigos (y porque no me funcionaba el plugin de blender2ogre para exportar modelos), decidimos tan solo reducir la cantidad de entidades en los niveles. Ahora el juego tarda menos en cargar y no da la sensación de haberse congelado.

También tardaba en cargar porque en algún punto se imprimían muchos mensajes, concretamente en el PhysicsManager, donde se ha añadido en addActorToScene una condicion para que solo se añada el actor a la escena fisica si este no tiene una escena atachada, y ya dejó de imprimir y la simulación física seguía funcionando. También si se quitaran más mensajes de debug a imprimir iría más rápido, pero eso es solo en debug, por que en release al no imprimir cosas de debug no habría diferencia.

## Sobre la activación y desactivación de escenas.

Tanto la carga como la activación de las escenas se ha movido al final del frame. Para ello, se ha creado el set _toLoadScenes para llevar la cuenta de las escenas que se tienen que cargar, y el mapa de escenas _toActiveScenes se ha cambiado por un mapa de booleanos, que llevan la cuenta de si tienen q hacerse copias de las escenas o usar la escena cargada en memoria. Adicionalmente, se ha considerado que tanto la activación como desactivación de escenas cancelase una activación o desactivación anterior. Es decir, antes, si activabas y luego desactivabas la misma escena en un solo frame, la escena se activaba y no se desactivaba. Ahora, si al activar una escena encuentra que ya está encolada para desactivar, la quita de la lista _toDeactiveScene y viceversa. Esto se ha tenido en cuenta también con las escenas a recargar.

## Sobre los log

### Porque usar std::format_string para evitar la creación de strings en debug en vez de const char* en log() y warning()

La razón por la que hemos usado format_string en vez de const char* es simplemente que usando const char* la comprobación se hace en runtime, pudiendo dar lugar a errores. Por otra parte, usando format_string se hace una comprobación durante compilación de que cada uno de los argumentos pasados tienen un lugar donde colocarse. Como tenemos que suponer que el usuario 'es idiota', preferimos que el error salte en compilación, pues es más fácil comprobar los errores durante esta.

### Source location y otras razones para usar c++20

Source_location como tal no es enteramente imprescindible, ya que podemos usar las macros que existen en c++17 y c++14 (`__FILE__`, `__LINE__` y `__func__`). Además, aunque format_string mencionado en el apartado anterior no está en la librería std en c++17, si que hay una librería, `fmt`, que se puede usar en c++17. 

Por lo tanto, se podría haber usado c++17. Aún así, preferimos usar c++20 por las comodidades que proporciona. 

## Sobre el posicionamiento del editor

Se ha tomado la decision de no incluir el editor en el propio motor debido a que este no es una parte fundamental de este. Obviando el hecho de que se podria incluso construir escenas sin su uso, la principal razón para no incluirlo es la propia naturaleza de su creacion y uso.

El editor es simplemente el de Unity, lo que nosotros aportamos es un Plugin el cual se puede usar en distintas versiones del propio Unity para asegurar y facilitar la correcta construccion de las escenas a partir de lo contruido en Unity. Por lo tanto, debido a que no hay una sola version en la que usar el plugin, que este puede ser descargado directamente desde el repositorio y que cada juego puede tener su propio proyecto unity sobre el cual trabajar nos hemos decidido por mantener dichos proyectos de Unity externos al directorio del motor.

## Sobre ajustes en movimiento del coche y obstaculos en formula parkour
Para hacer algo mas realista el movimiento y diferenciarlo del de Wolfespain se han tomado las siguientes medidas:
- Impedir el giro si el coche no esta en movimiento.
- Reducir el giro del coche poco a poco para que se vaya centrando.
- Arreglos en el giro maximo que se puede tener.

Por último en cuanto a la fisica poco realista de los conos, se ha tomado la decisión de cambiar los modelos de los conos por rocas para evitar la confusión en los jugadores.


## Sobre necesidad del destroyComponent en la ComponentFactory  

Aunque el destructor de la clase Component es virtual, y en teoría no debería haber problemas por usar un delete con los componentes del juego, creamos la funcion destroyComponent en la ComponentFactory para asegurarnos de que la misma dll que crea la memoria de dichos componentes, es la que la libera, para evitar posibles errores en caso de que las diferentes dll usen estandares distintos de c++ o usen implementaciones distintas del "new" y "delete"

## Sobre desacoplar RenderManager::initRender() del renderer hardcodeado
Al final se ha decidido dejar así, ya que no incluimos el fichhero ogre.cfg para la configuración de ogre y el renderer.

##  Sobre eliminar los warnings de compilación
Se han eliminado muchos warnings automáticos que tenían que ves con la inicialización de valores de variables y truncamiento de valores por parseos. Los warnings automáticos que genera
la exportación de las librerias se han terminado dejando.

## Otros
Arreglos generales: excepciones sin controlar a la hora de salir del juego, errores de compilación de dependencias de Ogre, debugging y testeo. Mejora de copia de assets al motor usando _robocopy_.

La pantalla de loading hecha y sale al cambiar escenas en los dos juegos, renombrado compType::UPDATE a compType::GAMEPLAY, reducción del tiempo de carga de escenas con el renderobject ya que cargaban otra vez la textura cuando ya estaba cargada y varios arreglos de bugs y errores.

Se han eliminado los #pragma once de los ficeros cpp que lo tenían.





