# **Pipeline de generación de contenido**

_Tabla resumen del pipeline para juegos, organizado por tipo de contenido y fase_

| **FASE** | **ARTE 2D** | **MODELADO/**<br><br>**ANIMACIÓN** | **SCRIPTING** | **DOCUMENTACIÓN** |
| --- | --- | --- | --- | --- |
| **Preproducción** | Definición del estilo visual en el GDD. Bocetos de texturas y elementos 2D. | Diseño de modelos 3D y animaciones en el GDD. | Definición de mecánicas y comportamientos en el GDD. | Estructura inicial de la documentación en el GDD. |
| **Creación** | Creación manual con Photoshop o recursos de internet (OpenGameArt, etc.). | Modelado en Blender o descarga de Sketchfab. Animaciones en Mixamo. | Escritura de scripts en Lua usando un IDE compatible. | Redacción de documentación técnica y de diseño. |
| **Formato de salida** | Texturas en formato .png. | Modelos en .mesh, animaciones en .mesh o .skeleton. | Scripts en archivos .lua. | Documentación en formato Doxygen. |
| **Integración** | Importación al módulo de renderizado (OGRE). | Importación al motor para renderizado y animación (OGRE). | Procesamiento por el módulo de scripting y traducción a C + +. | Automatización de la generación de documentación mediante GitHub Actions. |
| **Herramientas** | Photoshop, Polyhaven, OpenGameArt. | Blender, Mixamo, Sketchfab. | IDE compatible con Lua (Visual Studio Code, etc.). | Doxygen, GitHub Actions. |
| **Control de calidad** | Revisión de coherencia visual con el estilo definido. | Verificación de animaciones y modelos en el motor. | Pruebas de funcionalidad y depuración de scripts. | Revisión de la documentación generada y actualización constante. |
| **Automatización** | No aplica. | No aplica. | No aplica. | Automatización de la generación de documentación con Doxygen y GitHub Actions. |
| **Notas adicionales** | Texturas pueden ser reutilizadas o modificadas según necesidades del juego. | Animaciones y modelos pueden requerir ajustes para optimización. | Los scripts deben ser compatibles con el módulo de scripting del motor. | La documentación debe ser clara y estar vinculada a una página web para consulta. |

_Tabla resumen del pipeline para el motor, organizado por tipo de contenido y fase_

| **FASE** | **PREPRODUCCIÓN** | **ORG. DEL GRUPO** | **ORG. DEL PROYECTO** | **DOCUMENTACIÓN** |
| --- | --- | --- | --- | --- |
| **Descripción** | Diseño de la arquitectura del motor, división de módulos y componentes. | División en equipos de 2-4 personas para desarrollar módulos específicos del motor. | Estructura de directorios y automatización de la organización del proyecto. | Generación de documentación automática y vinculación a una página web. |
| **Actividades clave** | \- Diseño de módulos (Render, Física, UI, Sonido, Scripting, EC).<br><br>\- Definición de wrappers y componentes. | \- Weekly meetings para revisar avances.<br><br>\- División de trabajo en sprints. | \- Creación de directorios (Dependencias, Src, Tmp, Projects, Bin, Libs).<br><br>\- Automatización de organización de carpetas mediante scripts. | \- Uso de Doxygen para documentación automática.<br><br>\- Vinculación de la documentación a una página web. |
| **Herramientas** | \- Diseño de arquitectura en documentos o diagramas. | \- GitHub para control de versiones.<br><br>\- GitHub Actions para verificación de compilación. | \- Scripts para automatización de carpetas y compilación.<br><br>\- Visual Studio para gestión de proyectos. | \- Doxygen para generación de documentación.<br><br>\- GitHub Actions para automatización de la documentación. |
| **Resultados** | \- Arquitectura inicial del motor con módulos definidos. | \- Equipos organizados y trabajo distribuido eficientemente. | \- Estructura de directorios clara y automatizada. | \- Documentación técnica actualizada y accesible en línea. |
| **Notas adicionales** | \- La arquitectura está sujeta a cambios durante el desarrollo. | \- Cada equipo es responsable de documentar su código y explicar avances en reuniones. | \- Los directorios Bin y Libs contienen ejecutables y bibliotecas necesarias para el motor. | \- La documentación debe ser clara y mantenerse actualizada durante todo el desarrollo. |

## **1-Motor**

### **1.1-Preproducción:**

- **Diseño de arquitectura**

Antes de comenzar el desarrollo se hará un diseño de la arquitectura del propio motor, dividiendo los módulos necesarios y planteando distintos componentes y wrappers necesarios para el funcionamiento del motor, todo ello estando abierto al cambio una vez iniciado el desarrollo.

### **1.2-Organización del grupo**

- **División en equipos**

En el grupo se harán equipos de entre 2 y 4 personas los cuales desarrollarán e implementarán los distintos módulos, wrappers y componentes relacionados a cada apartado del motor (Render, Física, UI, Interfaz, Sonido, Scripting, EC).

Cabe destacar que no todos estos elementos se desarrollarán al mismo tiempo, ni tampoco tendrán el mismo peso, por lo que un equipo puede que desarrolle dos de ellos en distintas fechas. Estos grupos iran cambiando de integrantes en fución de las necesidades del equipo y de los módulos.

- **Weekly meetings y división de trabajo dentro del equipo**

Cada equipo deberá repartir el trabajo entre sus miembros durante sprints. Está división del trabajo es individual en cada equipo y externa al resto de equipos. Se define la unidad del sprint en 1 semana por sprint.

No obstante un día a la semana los equipos deberán explicar al resto de integrantes del grupo las implementaciones que hayan realizado durante esa semana, tanto diciendo que han desarrollado como explicando su funcionamiento por encima si fuese necesario para la comprensión del resto del equipo. A esto le acompañará una correcta documentación del código que deberá ser observada por los integrantes del equipo.

- **Organización global y GitHub**

Se utilizará GitHub como sistema de control de versiones, dividiendo el trabajo del grupo en ramas que representarán cada uno de los módulos anteriormente mencionados. Sin embargo, cabe la posibilidad de usar más de una rama por módulo.

Por otro lado se usará github actions para automatizar algunos controles sobre la subida de código en todas las ramas, como por ejemplo verificar la compilación exitosa en todas las configuraciones

### **1.3-Organización del proyecto**

- **Directorios**

Para el motor se crearán distintos Directorios con objetivos específicos. Dichas Directorios son:

- Dependencias: en este directorio se encontrará el código fuente de los distintos deployments que utilicemos para el desarrollo de los módulos del motor.
- Src: directorio donde se crearan los distintos .cpp y .h referentes al proyecto.
- Tmp: directorio donde se enviaran los archivos generados por VS los cuales deban ser eliminados para el lanzamiento final del motor y los juegos.
- Projects: directorio que contendrá los datos de la solución de VS, siendo estos el .vcxproj, el .filters y el .user.
- Bin: directorio donde se encontrarán los ejecutables en los distintos sistemas y configuraciones, en él también se podrá encontrar una subcarpeta de assets que serán utilizados en los distintos juegos.
- Libs: directorio en el cual se localizaron las libs necesarias para los distintos módulos del motor. Cabe destacar que están libs no son las creadas por el equipo, por lo que la carpeta internamente no estará subdividida al no ser consultada por los miembros del equipo.
- Bats: directorio que contiene todos los .bat de compilación automática tanto de dependencias como del motor.
- **Automatización**

Más adelante se usará un script automatizado para la organización de carpetas del juego, incluyendo en la carpeta correspondiente los .h que sean necesarios del motor, así como los .lib, y generando una carpeta con el ejecutable del motor,las dll del motor y la dll del juego para poder ejecutar correctamente el juego.

### **1.4-Documentación del código**

Para la documentación del código, se usará **doxygen**, una herramienta mediante la cual siguiendo unos criterios en los comentarios se puede obtener una documentación de calidad y automática del motor al mismo tiempo que se van desarrollando los elementos del mismo. Es posible que también se vincule la documentación a una página web para poder consultar la documentación desde internet.

## **2-Juegos**

### **2.1-Preproducción:**

- **Diseño de juego**

Creación del GDD donde se definan todas las mecánicas que se quieran implementar dentro del juego (sujeto a cambios durante el desarrollo), y donde se defina el tipo de estilo visual que tendrá junto con qué historia se va a contar (si es que la tiene y es primordial para el arte).

- **Diseño de niveles**

Creación de bocetos de la estructura de los niveles sobre cómo el jugador los puede recorrer, qué enemigos se posicionan en qué parte del mapa, y qué ítems se posicionan en el mapa del nivel. Además de definir en estos las condiciones de victoria y derrota para ver cómo el jugador se puede pasar el juego.

<https://app.dungeonscrawl.com/>

### **2.2-Organización:**

El **equipo se dividirá en dos grupos**, cada uno de ellos **encargado** de desarrollar **uno de los juegos**.

**Entre dichos equipos** se asegurará la presencia de **al menos uno** de los **integrantes** que hayan **desarrollado cada módulo del motor**, para así asegurar un **mayor pulido** en cada característica **independientemente** de los **conocimientos generales** que tendrá el propio equipo de todos los módulos.

(Quizá hacer esto?)A pesar de esto se intentará enfocar cada miembro del equipo en implementar en el juego características haciendo uso de los módulos y componentes que no haya hecho el mismo, esto sirviendo como un test final para el motor.

### **2.2-Creación de Assets:**

- **Modelos 3D**

Se crea el modelo en blender o sacados de internet (mediante páginas como Sketchfab), se exporta en **_.mesh_**, se incluye en la carpeta Assets y Ogre carga la malla en el juego.

- **Texturas 2D / Imágenes**

Se utilizarán recursos sacados de internet, además de crearse manualmente con programas como photoshop, Polyheaven, luego se exportan en formato **_.png,_** y se carga en el módulo correspondiente del motor (UI/Render)

- **Animaciones**

Las animaciones serán sacadas de Internet(p.e : Mixamo) o creadas en blender, se exportan en formato **.mesh** / **.skeleton** y Ogre se encarga de cargarlas

- **Sonidos**

Internet/ sonidos propios que se exportan en formato **_.mp3, .ogg_** y los carga el módulo de sonido (FMOD)

- **Webs de donde sacar assets**

<https://opengameart.org/>

<https://free3d.com/3d-models/blender>

<https://sketchfab.com/feed>


## Cómo exportar de Blender a Ogre
- 1- Primero bajarse el siguiente repo de github: https://github.com/OGRECave/blender2ogre
- 2- Coger la carpeta io_ogre del repo y ponerla en el directorio de tu instalación de Ogre en ```/scripts/addons_core```  
- 3- Hacer doble clic en el .bat compilarToolsOgre.bat y copiar el XMLConverter.exe que ha sacado y moverlo a un lugar seguro. Además necesitas el OgreMain.dll en version release en la misma ubicacion que el XMLConverter.
- 4- En blender, entrar a ```Edit > Preferences > Add-Ons``` y activar el addon de Ogre. Además en su configuración en la sección ```OGRETOOLS_XML_CONVERTER``` ponemos la ubicación de nuestro XMLConverter.exe  
- 5- Ahora queda exportar, importante notar que si son varios meshes exportará como varios meshes por lo que se debe hacer varios CTRL-J para unirlo todo a un solo mesh antes.  
Al hacer CTRL-J es importante que compartan nombre de UV MAP, sino se rompen los UV de textura y salen mal, se puede comprobar el nombre en la sección UV maps en el símbolo del triangulo verde al seleccionar objeto.
Para las animaciones, en la pestaña actionEditor del DopeSheet se pueden ver la cantidad de animaciones que se van a exportar y darles un nombre.
- 6- Ahora meter los materiales, texturas, .mesh y .skeleton a el sitio de los assets.

## Cómo exportar de Unity a Ogre
- 1- En el package manager de unity bajarse el paquete ```fbx exporter```
- 2- Meter todo el modelo en un GameObject padre, hacer doble clic en él y darle a export as fbx. En el ajuste de ```export format``` poner binary en vez de ascii.
- 3- Arrastrar el fbx a blender y hacer el mismo procedimiento que arriba.

### **2.3-Integración con el motor:**

- **Importación de assets**

Dependiendo del módulo del motor a usar (renderizado, sonido, etc), los assets se importarán al formato que el módulo pueda usar, una vez esté el módulo del motor terminado.

### **2.4-Programación de gameplay:**

- **Scripting**

Se crean los script en cualquier IDE que soporte lua, serán procesados por el módulo de scripting y traducidos a código en c++

### **2.5-Edición/Creación de escenas:**

Las escenas del juego se editaran usando el editor de unity (versión por definir) colocando objetos 3D con un componente que guardará la información que nos interese para el motor (componentes, datos de dichos componentes…), luego un script se ocupará de parsear la información para adaptarla a un formato propio, a partir del cual el propio motor ya será capaz de cargar la escena.

### **6-Creación de build/instalador:**

- **Debug y Release:**

Tendremos dos carpetas para almacenar las build de debug y release, y dentro de cada una la versión 32 bits y 64 bits.

### **7-Otros apuntes**

El motor estará preparado para poder usar carga en “caliente” de los juegos, evitando la carga innecesaria de las .dll del motor entre varias ejecuciones del juego, recompilando solo el código del juego.

Para la compilación automática , se subirán todos los archivos de código fuente tanto del motor como de las dependencias del motor al repositorio. El script se encargará de compilar primero todas las dependencias y después los módulos del motor, en sus correspondientes carpetas para dejar la configuración lista para el programador.

## **3-Deployment**

Platform-Specific Builds: Windows.

Version Control: Git

Dependencias de render: OGRE

Dependencias de input: SDL2

Dependencias de interfaz: SDL2

Dependencias de físicas: PHYSX

Dependencias de sonido: FMOD

Project Management: GitHub Proyects, Discord.

Documentación: Doxygen (Automatizada através de github actions)


## **4-Modulo gameTest**

El modulo gameTest es un modulo provisional para agilizar y facilitar el testeo del motor en la propia solucion de VS del motor.

En este modulo estarán todos los componentes de testeo que necesiten usar todas las ramas, con lo cual no debería haber conflictos ya que cada rama tiene sus clases que tienen nombres distintos.

En el main del modulo, tiene que haber un metodo register component (implementado en el cpp), el cual incluye todos los componentes de testeo y llama al correspondiente registerComponent, para registrar cada componente en la componentFactory

Ademas en la carpeta assets/scenes/ estarán todas las escenas de testing, siguiendo el formato especificado en el sceneLoader, la idea es que cada rama tenga una escena distinta

Con respecto al formato del scene loader, cabe destacar que el nombre del tipo de componente especificado en los ficheros .lua, debe ser exactamente el devuelto por "typeid(T).name()", donde T es el tipo de componente

En la carpeta build hay un archivo vdk_engine.cfg , el cual tiene variables de configuracion del motor, entre las cuales se encuentra el nombre de la escena inicial, cada rama tendra que indicar el nombre de su escena en este fichero




