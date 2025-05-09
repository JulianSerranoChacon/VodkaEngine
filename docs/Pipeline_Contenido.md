# Pipeline de generación de contenido

_Tabla resumen del pipeline para juegos, organizado por tipo de contenido y fase_

| **FASE**               | **ARTE 2D**                                                            | **MODELADO/**`<br><br>`**ANIMACIÓN**                 | **SCRIPTING**                                                      | **DOCUMENTACIÓN**                                                            |
| ---------------------------- | ---------------------------------------------------------------------------- | ------------------------------------------------------------------- | ------------------------------------------------------------------------ | ----------------------------------------------------------------------------------- |
| **Preproducción**     | Definición del estilo visual en el GDD. Bocetos de texturas y elementos 2D. | Diseño de modelos 3D y animaciones en el GDD.                      | Definición de mecánicas y comportamientos en el GDD.                   | Estructura inicial de la documentación en el GDD.                                  |
| **Creación**          | Creación manual con Photoshop o recursos de internet (OpenGameArt, etc.).   | Modelado en Blender o descarga de Sketchfab. Animaciones en Mixamo. | Escritura de scripts en Lua usando un IDE compatible.                    | Redacción de documentación técnica y de diseño.                                 |
| **Formato de salida**  | Texturas en formato .png.                                                    | Modelos en .mesh, animaciones en .mesh o .skeleton.                 | Scripts en archivos .lua.                                                | Documentación en formato Doxygen.                                                  |
| **Integración**       | Importación al módulo de renderizado (OGRE).                               | Importación al motor para renderizado y animación (OGRE).         | Procesamiento por el módulo de scripting y traducción a C + +.         | Automatización de la generación de documentación mediante GitHub Actions.        |
| **Herramientas**       | Photoshop, Polyhaven, OpenGameArt.                                           | Blender, Mixamo, Sketchfab.                                         | IDE compatible con Lua (Visual Studio Code, etc.).                       | Doxygen, GitHub Actions.                                                            |
| **Control de calidad** | Revisión de coherencia visual con el estilo definido.                       | Verificación de animaciones y modelos en el motor.                 | Pruebas de funcionalidad y depuración de scripts.                       | Revisión de la documentación generada y actualización constante.                 |
| **Automatización**    | No aplica.                                                                   | No aplica.                                                          | No aplica.                                                               | Automatización de la generación de documentación con Doxygen y GitHub Actions.   |
| **Notas adicionales**  | Texturas pueden ser reutilizadas o modificadas según necesidades del juego. | Animaciones y modelos pueden requerir ajustes para optimización.   | Los scripts deben ser compatibles con el módulo de scripting del motor. | La documentación debe ser clara y estar vinculada a una página web para consulta. |

_Tabla resumen del pipeline para el motor, organizado por tipo de contenido y fase_

| **FASE**              | **PREPRODUCCIÓN**                                                                                                  | **ORG. DEL GRUPO**                                                                              | **ORG. DEL PROYECTO**                                                                                                                             | **DOCUMENTACIÓN**                                                                                               |
| --------------------------- | ------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------- |
| **Descripción**      | Diseño de la arquitectura del motor, división de módulos y componentes.                                                | División en equipos de 2-4 personas para desarrollar módulos específicos del motor.                | Estructura de directorios y automatización de la organización del proyecto.                                                                           | Generación de documentación automática y vinculación a una página web.                                            |
| **Actividades clave** | \- Diseño de módulos (Render, Física, UI, Sonido, Scripting, EC).`<br><br>`\- Definición de wrappers y componentes. | \- Weekly meetings para revisar avances.`<br><br>`\- División de trabajo en sprints.               | \- Creación de directorios (Dependencias, Src, Tmp, Projects, Bin, Libs).`<br><br>`\- Automatización de organización de carpetas mediante scripts. | \- Uso de Doxygen para documentación automática.`<br><br>`\- Vinculación de la documentación a una página web.  |
| **Herramientas**      | \- Diseño de arquitectura en documentos o diagramas.                                                                     | \- GitHub para control de versiones.`<br><br>`\- GitHub Actions para verificación de compilación. | \- Scripts para automatización de carpetas y compilación.`<br><br>`\- Visual Studio para gestión de proyectos.                                     | \- Doxygen para generación de documentación.`<br><br>`\- GitHub Actions para automatización de la documentación. |
| **Resultados**        | \- Arquitectura inicial del motor con módulos definidos.                                                                 | \- Equipos organizados y trabajo distribuido eficientemente.                                          | \- Estructura de directorios clara y automatizada.                                                                                                      | \- Documentación técnica actualizada y accesible en línea.                                                          |
| **Notas adicionales** | \- La arquitectura está sujeta a cambios durante el desarrollo.                                                          | \- Cada equipo es responsable de documentar su código y explicar avances en reuniones.               | \- Los directorios Bin y Libs contienen ejecutables y bibliotecas necesarias para el motor.                                                             | \- La documentación debe ser clara y mantenerse actualizada durante todo el desarrollo.                               |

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

[https://app.dungeonscrawl.com/](https://app.dungeonscrawl.com/)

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

[https://opengameart.org/](https://opengameart.org/)

[https://free3d.com/3d-models/blender](https://free3d.com/3d-models/blender)

[https://sketchfab.com/feed](https://sketchfab.com/feed)

### **2.3-Integración con el motor:**

- **Importación de assets**

Dependiendo del módulo del motor a usar (renderizado, sonido, etc), los assets se importarán al formato que el módulo pueda usar, una vez esté el módulo del motor terminado.

### **2.4-Programación de gameplay:**

- **Scripting**

Se crean los script en cualquier IDE que soporte lua, serán procesados por el módulo de scripting y traducidos a código en c++

### **2.5-Edición/Creación de escenas:**

Las escenas del juego se editaran usando el editor de unity (versión por definir) colocando objetos 3D con un componente que guardará la información que nos interese para el motor (componentes, datos de dichos componentes…), luego un script se ocupará de parsear la información para adaptarla a un formato propio, a partir del cual el propio motor ya será capaz de cargar la escena.

### **2.6-Creación de build/instalador:**

- **Debug y Release:**

Tendremos dos carpetas para almacenar las build de debug y release, y dentro de cada una la versión 32 bits y 64 bits.

### **2.7-Otros apuntes**

El motor estará preparado para poder usar carga en “caliente” de los juegos, evitando la carga innecesaria de las .dll del motor entre varias ejecuciones del juego, recompilando solo el código del juego.

Para la compilación automática , se subirán todos los archivos de código fuente tanto del motor como de las dependencias del motor al repositorio. El script se encargará de compilar primero todas las dependencias y después los módulos del motor, en sus correspondientes carpetas para dejar la configuración lista para el programador.

### **2.8-Creacion y cargado de Componentes (proyecto)**

En este punto vamos a ver como crear, guardar y cargar un componente en el motor de VodkaEngine.

#### Creacion del componente

```cpp
#ifndef TEST_COMPONENT_H
#define TEST_COMPONENT_H

#include "VDK_EC/Component.h"

class TestComponent : public vdk_EC::Component {

    void initSerializedFields(std::unordered_map<std::string, vd_EC::SerializedObject> const& map) override;

    void update() override;
}

#endif // !TEST_COMPONENT_H
```

Un Componente debe tener las siguientes caracteristicas obligatoriamente.

La primera es heredar de vdk_EC::Component

La segunda es hacer un override de initSerializedFields, en donde se debe declarar la inicializacion, pasando de un unorderedmap que tiene los nombres de la variable y la variable en formato SerializedObject a las variables del componente, ya con los datos casteados. Para hacer dicho casteo es necesario llamar al siguiente metodo, el cual comprueba que la variable exista en el mapa y sea del tipo correcto, implementando control de errores y lanzando una excepción si algo falla. Dicho metodo esta definido en Serializable

```cpp

//Serializable.h

template<typename T>
T getValue(std::unordered_map<std::string, SerializedObject> map, std::string variableName) {}

```

Ejemplo de uso :

```cpp
_meshName = getValue<std::string>(map, "mesh");
```

Tambien existe otro metodo definido en el propio SerializedObject, que es el que se muestra a continuación, no se recomienda su uso ya que no tiene control de errores (aunque lanzara una excepcion si el tipo es invalido, del tipo std::bad_variant_access)

```cpp
template<typename T>
inline T getCastedBasicValue() {

    if (basic) {
        return std::get<T>(value.value())
    }

}
```

En caso de ser un valor basico (Ej: int, string, bool...) o bien haciendo tu mismo el casteo en el inicializador en caso de los tipos complejos (vector, stack, list, map, struct...). Para los tipos complejos es necesario saber que en lugar de recibir un SerializableObject se recibira un unorderMap de tipo string SerilizeObject sobre el cual se debera iterar o en su defecto buscar las variables especificas.

Ademas hay que hacer un override del metodo clone(), para que las copias de objetos funcionen correctamente:

```cpp
//T es el nombre del componente creado
virtual Component* clone() const override {
    return new T(*this);
}
```

La tercera es hacer un override del metodo update, ya implementando lo necesario en dicho metodo.

#### Declaracion en el bucle principal

Una vez tienes tu componente montado debes registrarlo para el correcto funcionamiento.

Para ello dentro de la clase BasicComponentsMain.cpp en el metodo registerEngineComponents() añade la siguiente linea de codigo con tu componente concreto.

```cpp
void registerEngineComponents() {
    vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_EC::MyComponent>();
}
```

Es importante que no borres el registro del resto de componentes o fallaran. (Ese es el error que sale del gameObject, TestComponent no estaba declarado ahi y por tanto aparecia ese error al no reconocerse el componente.)

![alt text](img\errorFaltaDeRegistro.png)

#### 'Momentaneo' Harcodear el componente en la escena de prueba

Ahora mismo no esta implementado el guardado de escenas, por lo tanto se debe harcodear la informacion del componente y las entidades en el fichero .lua. Para ello lo primero es entender cada uno de los campos del fichero:

```LUA

Scene = {

    GameObjects = {

        {

            name = "GameObjectX", --Nombre del GameObject
            isActive = true, --Indica si el gameObject esta activo o no
            id = 0, --Identificador unico entidad
  
            Components = {
  
                {
  
                    className = "class vdk_EC::MyComponent", -- Nombre del componente, es importante añadir el class vdk_X:: o no funcionara correctamente el cargado, en un futuro esto se facilitara
                    isEnable = true, --Indica si el componente debe estar activado al inicio
                    id = 0, --Identificador unico componente
  
                    --Todas las variables las cuales se necesiten para inicializar el componente, esto incluye referencias que por ahora se escribiran en formato string.

                    --name es el nombre de la variable que se buscara, sirve para diferenciar variables de un mismo tipo pero que representen datos distintos
                    --value, es el valor con el que se inicializa dicha variable en el componente
                    --typeX, es el tipo del componente al que se casteara Una vez se cargue. El numero de X se utiliza para los valores complejos, indicando asi el tipo de los datos internos en el, por ejemplo un vector de enteros seria type0=vector type1=int.

                    --Condiciones especiales
                        --Los vectores tendran en value una tabla con valores en lugar de un valor
                        --Los map y unorderedMap tendran en value una tabla en la que se indique esplicitamente el name (key) y el value
                        --Los structs deben definir para cada valor en el value su name, value y type, casi como si se declarara todo desde 0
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

Una vez entendemos el funcionamiento del fichero ya solo queda crear una nueva instancia y hardcodear los valores segun lo necesitemos. Una vez acabado este paso deberia funcionar perfectamente el cargado del componente establecido. Si no funcionase revisar la consola en busca de errores comunes (Fallo al escribir un nombre, tipo a castear no implementado en el casteo, ruta erronea del archivo, Componente no registrado...).

Si no se es capaz de detectar el bug contactar con Adrian o Samuel en su defecto.

Para mas informacion revisar el MyComponent en la clase EC_Main.h en donde esta declarado.


### **2.9-Creacion y cargado de Componentes (Unity)**

En este punto vamos a ver como declarar GameObjects y Componentes en Unity para la exportacion de su informacio en un archivo .lua.

#### Declaracion de GameObjects

- Nos creamos un GameObject en la scene de unity, dicho GameObject se le debe asignar el nombre por el que se le quiere guardar y asegurarse que la casilla de isActive este marcada o desmarcada segun como se desee.

![alt text](img\nombreActiveGameObject.png)

- Despues a dicho GameObject se debe asignar el script **GameObjectInfo**. Dicho script cuenta con tres apartados los cuales seran asignados automaticamente, por lo que con asignarlo sera suficiente.

![alt text](img\gameObjectInfo.png)

#### Declaracion de Componentes

La declaracion de los componentes es compleja y presenta distintos apartados, por lo tanto vamos a dividir esta seccion en tres subsecciones: creacion de un componente, uso de un componente y variables de un componente.

#### Creacion de un Componente

Primero que nada, cabe destacar que como usuario solo debes crear los componentes de funcionalidades propias que hayas creado. Todos los componentes internos del motor ya estan incluidos dentro del PlugIn.

- Para crear un componente primero crea un script con el siguiente nombre: VDK_{Nombre del componente}. Por ejemplo VDK_Transform.

- Una vez este el script creado metete dentro y haz que este herede de ComponentBase en lugar de MonoBehaviour.
```cs
public class VDK_TestComponent : ComponenteBase
```

- Al heredar de ComponentBase el trato del nombre, id y isEnable del componente se hara automaticamente. Simplemente debes asegurarte de tener el componente activado o no segun como se desee. De la misma forma el nombre del componente debe estar construido como se indica anteriormente.

#### Variables de un Componente

El trato a las variables de inicializacion que puede tener un componente se divide en cuatro subgrupos. Independientemente de esto, hay varios puntos globales que deben tener todas la variables:

- El nombre con el que se declaren sera el nombre por que el que se debera buscar en el serializableObject al cargar la escena del archivo .lua.
- Cualquier referencia a otros GameObject o Componentes se hara mediante integers que correspondan con el id de dichos elementos.
- Todas las variables deben ser declaradas como publicas.
- Hay una variable dentro de ComponentBase llamada Vdk_type, en ella se debe especificar el modulo en el que se encuentra el componente. Por defecto esta puesto vdk_basic_component.

#### Variables de Tipo Basico

- Estas son las declaraciones mas simples, tan solo se escoge el tipo deseado y se hace una referencia a el en el script. 
- Su valor se inicializara desde el editor puesto que al ser publico aparecera en el inspector. No obstante se pueden poner algunos valores por defecto en la declaracion de la variable.
- Aqui hay algunos ejemplos de declaraciones: 
    ```cs
    public class VDK_TestComponent : ComponentBase 
    {
        public float position;
        public double scale;
        public string hola = "Hola";
        public bool isReady = true;
    ```

    - ![alt text](img\ejemplosEditorTiposBasicos.png)

#### Variables de Tipos Indexados (vector, list, stack...)
- Estas variables tiene dos formatos, los unidimensionales y los multidimensionales.
- Para declarar una variable de estos tipos el usuario debe crear una variable array del subtipo deseado.
- En el caso de los unidimensionales sera posible inicializar mediante el editor los distintos apartados del array, por lo que no sera necesario especificarlos por medio del script, aunque es posible poner un valor por defecto.
- En el caso de los arrays multidimensionales, estos deberan declararse siguiendo el estilo de c++ ([ ][ ]) en lugar de el de c# ([ , ]).
- Ademas los arrays multidimensionales solo podran ser inicializados dentro del script del componente.
- El formato para crear los arrays es el siguiente:
    ```cs
    public float[] testStack;
    public float[][] testVector = {new float[] {10, 15}, new float[] {45, 50}, new float[] {6, 11}};
    ```

    - ![alt text](img\ejemplosEditorTiposIndexados.png)

#### Variables de Tipos Key/Value (map, unordered_map)
- Para declarar una variable de este tipo se debera hacer uso de la clase SerializableDictionary, en la cual mediante templates se declarara el tipo de valor para las keys y el tipo de valor para las variables.
- Este tipo de variable es perfectamente serializable desde el editor. 
- No obstante, si quisieramos poner valores por defecto seria necesario completar el SerializableDictionary con una instancia de una Lista que sea del tipo de la clase propia PairKeyValue.
- El formato para ambas declaraciones es el siguiente:
    ```cs
    public SerializableDictionary<string, float> testMap;

    public SerializableDictionary<string, float> testMap2 = new SerializableDictionary<string, float>(new List<PairKeyValue<string, float>>) 
    {
        new PairKeyValue<string, float>("uno", 1),
        new PairKeyValue<string, float>("dos", 2)
    }
    ```

    - ![alt text](img\ejemplosEditorTiposKeyValue.png)

#### Variables de Tipos Struct
- Para declarar una variable de este tipo simplemente dentro del componente debes declarar el struct y despues tener una instancia de este como una variable en dicho componente.
- Las variables dentro del struct siguen el mismo formato que hemos visto anteriormente.
- El struct se inicializara desde el editor. Para ello el struct que te crees debe incluir la linea [System.Serializable]. En caso de querer establecer unos valores por defecto, sera necesario declarar un constructor en el struct para despues inicializarlo con un MyStruct x = new MyStruct()
- El formato para la declaracion es el siguiente:
    ```cs
    [System.Serializable]
    public truct MyStruct
    {
        public int myInt;
        public float myFloat;
        public string myString;
    }
    public MyStruct myStructInstance;
    ```

    - ![alt text](img\ejemplosEditorStructs.png)

#### Variables de Tipo Enum
- Para declarar una variable de tipo enum, dentro de la propia clase se definira el enum, tras lo cual se hara una instancia publica con el valor especifico del enum que debera de tomar.
- Sera necesario escribir [Serializable] por encima de la declaracion del enum para que este aparezca en el editor.
- El formato para la declaracion es el siguiente:
    ```c#
    [Serializable]
    public enum RigidbodyType
    {
        Dynamic, 
        Static
    }

    [Tooltip("Tipo de Rigidbody")]
    [Header("Tipo de Rigidbody")]
    public RigidbodyType rigidbodyType = RigidbodyType.Dynamic;
    ```

    - ![alt text](img\ejemplosEditorTipoEnum.png)

#### Variables Referencia
- Las variables referencia solo pueden ser para GameObjects o Componentes que hereden de ComponentBase, no pudiendo tener referencias de ningun otro tipo.
- Dichas referencias deben de hacerse teniendo la variable publica, no mediante el uso de SerializeField.
- El formato para la declaracion es el siguiente:
    ```cs
    public GameObject myGOReference;

    public VDK_LightComponent myComponentReference;
    ```

    - ![alt text](img\ejemplosEditorTiposReferencia.png)

#### Uso de un componente

- Para usar un componente simplemente ubicalo en la seccion de scripts. Una vez ubicado solamente tienes que arrastrarlo al GameObject especifico y ya estara listo.

### 2.10 Guardado de Prefabs
- Para que un prefab del proyecto sea almacenado dentro del respectivo prefabs.lua sera necesario tener la declaracion del prefab dentro de una carpeta llamada **Prefabs** obligatoriamente.

- Dentro de dicha carpeta se pueden generar las subcarpetas y organizacion que se desee. Además cualquiero otro elemento dentro de dicha carpeta que no sea un prefab sera totalmente ignorado en el archivo de guardado.


### 2.11 Cómo exportar de Blender a Ogre

- 1- Primero bajarse el siguiente repo de github: https://github.com/OGRECave/blender2ogre
- 2- Coger la carpeta io_ogre del repo y ponerla en el directorio de tu instalación de Ogre en ``/scripts/addons_core``
- 3- Hacer doble clic en el .bat compilarToolsOgre.bat y copiar el XMLConverter.exe que ha sacado y moverlo a un lugar seguro. Además necesitas el OgreMain.dll en version release en la misma ubicacion que el XMLConverter.
- 4- En blender, entrar a ``Edit > Preferences > Add-Ons`` y activar el addon de Ogre. Además en su configuración en la sección ``OGRETOOLS_XML_CONVERTER`` ponemos la ubicación de nuestro XMLConverter.exe
- 5- Ahora queda exportar, importante notar que si son varios meshes exportará como varios meshes por lo que se debe hacer varios CTRL-J para unirlo todo a un solo mesh antes.Al hacer CTRL-J es importante que compartan nombre de UV MAP, sino se rompen los UV de textura y salen mal, se puede comprobar el nombre en la sección UV maps en el símbolo del triangulo verde al seleccionar objeto.
  Para las animaciones, en la pestaña actionEditor del DopeSheet se pueden ver la cantidad de animaciones que se van a exportar y darles un nombre, para cada animación hay que ponerla en fake user (darle al escudo) y
  luego darle al botón stash para cada una.
- 6- Ahora meter los materiales, texturas, .mesh y .skeleton a el sitio de los assets.

### 2.12 Cómo exportar de Unity a Ogre

- 1- En el package manager de unity bajarse el paquete ``fbx exporter``
- 2- Meter todo el modelo en un GameObject padre, hacer doble clic en él y darle a export as fbx. En el ajuste de ``export format`` poner binary en vez de ascii.
- 3- Arrastrar el fbx a blender y hacer el mismo procedimiento que arriba.

### 2.13 Como gestionar el input

La gestion del input necesita que se definan una serie de acciones que representaran cosas como _saltar_, _moverse_, _mirar_. Una vez creadas las acciones se tienen que asociar a los inputs que haran que sus datos varien. Por ultimo se debe conectar a las acciones funciones atraves de las cuales procesaremos el estado de una accion.

> Toda la gestion de las acciones se realiza buscando las acciones por su nombre, por lo que es importante no cometer errores de escritura

#### Registro de aciones y asociacion a botones

```CPP
//Por ahora se hara la creacion y enlazado con botones en el resgister components
//Idealmente se dara soporte para cargar los mapas de un fichero
void registerComponents()
{

//Registro de componentes ...

    vdk_input::InputManager* input = vdk_input::InputManager::getInstance();

    //Se crea una accion que generara datos de ejes xy
    input->addAction(vdk_input::Action::eActionType::AXIS, "Move");
    //Establece el comportamiento de ejes para teclas
    input->getAction("Move")->setKeyAxis(
        SDL_SCANCODE_W, SDL_SCANCODE_S, SDL_SCANCODE_A, SDL_SCANCODE_D);
    input->bindAction(SDL_SCANCODE_W, "Move");
    input->bindAction(SDL_SCANCODE_S, "Move");
    input->bindAction(SDL_SCANCODE_A, "Move");
    input->bindAction(SDL_SCANCODE_D, "Move");
    //Los sticks del mando tienen que enlazarse por una parte con el eje X y por otra con el eje Y
    input->bindAction(SDL_CONTROLLER_AXIS_LEFTX, "Move");
    input->bindAction(SDL_CONTROLLER_AXIS_LEFTY, "Move");

    //Se crea una accion que respoondera ante la interaccion con un "boton" ya sea Teclado, mando o del raton
    input->addAction(vdk_input::Action::eActionType::BUTTON, "Jump");
    //enlazado con una tecla del teclado
    input->bindAction(SDL_SCANCODE_SPACE, "Jump");
    //enlazado con un boton del mando
    input->bindAction(SDL_CONTROLLER_BUTTON_A, "Jump");
    //enlazado con un boton del raton
    input->bindAction(0, "Jump");

}
```

> Se recomienda Mirar las opciones de cada tipo de binding

#### Suscripcion a acciones

Las acciones solo se asociaran con funciones que sean de al forma `void (const ActionContext &)` para poder informar del estado de la accion. Para ello se empleara una macro para realizar la suscripcion a esa accion y la desuscripcion en los metodos `onEnable` y `onDisable` de los componentes

```CPP
void MyClass::onEnable()
{
    //...
    bindInputActionToFunc("PlayerMove", &PlayerMovement::move, this);
    //...
}

void PlayerMovement::onDisable()
{
    //...
    unbindInputActionToFunc("PlayerMove", &PlayerMovement::move, this);
    //...
}
```

> Es importante que la suscripcion y la desuscripcion se realicen sobre la misma funcion con el mismo nombre de accion

### 2.14 Exportar escena y prefabs de Unity a lua para escenas de testing

Desde Unity, con la escena abierta. En la barra de acciones superior, hacer click en VodkaEngine - Exportar escena a Lua

![alt text](image.png)

Hacer click en Generar.

Para probar la escena, cambiar de carpeta a build/Assets/scenes y cambiarle el nombre. 

En la carpeta build, abre vdk_engine.cfg y cambia el valor del parametro `firstSceneName:` al nombre de la escena de prueba que has creado.

### 2.15 Añadir Música y Sonidos usando SoundEmiter

Al añadir sonidos es MUY importante que el AudioID (que puede ser texto) sea diferente entre sonidos diferentes. Es decir, si en dos escenas usas la misma música lo pudes poner con la misma ID, pero dos músicas diferntes tendrán que estar si o sí con IDs distintas.

Muy importantes también las rutas relativas.

El resto de la información se encuentra en la documentación del propio SoundEmiter.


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
