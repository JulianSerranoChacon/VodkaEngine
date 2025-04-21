El plugin Guardado Escena Motor VodkaEngine permite crear escenas desde unity las cuales seran exportadas a un .lua que podra ser cargado desde el motor de VodkaEngine, facilitando asi la construccion de juegos. En este archivo se procedera a explicar como usar los scripts necesarios para la construccion de tales escenas.

DECLARACION DE GAMEOBJECT

- Nos creamos un GameObject en la scene de unity, dicho GameObject se le debe asignar el nombre por el que se le quiere guardar y asegurarse que la casilla de isActive este marcada o desmarcada según como se desee.

- Después a dicho GameObject se debe asignar el script **GameObjectInfo**. Dicho script cuenta con tres apartados los cuales serán asignados automáticamente, por lo que con asignarlo será suficiente.

DECLARACION DE COMPONENTES

La declaración de los componentes es compleja y presenta distintos apartados, por lo tanto vamos a dividir esta sección en tres subsecciones: creación de un componente, uso de un componente y variables de un componente.

CREACION DE COMPONENTE

Primero que nada, cabe destacar que como usuario solo debes crear los componentes de funcionalidades propias que hayas creado. Todos los componentes internos del motor ya están incluidos dentro del PlugIn.

- Para crear un componente primero crea un script con el siguiente nombre: VDK_{Nombre del componente}. Por ejemplo VDK_Transform.

- Una vez este el script creado metete dentro y haz que este herede de ComponentBase en lugar de MonoBehaviour.

- Al heredar de ComponentBase el trato del nombre, id y isEnable del componente se hará automáticamente. Simplemente debes asegurarte de tener el componente activado o no según como se desee. De la misma forma el nombre del componente debe estar construido como se indica anteriormente.

VARIABLES DE UN COMPONENTE

El trato a las variables de inicialización que puede tener un componente se divide en cuatro subgrupos. Independientemente de esto, hay varios puntos globales que deben tener todas la variables:

- El nombre con el que se declaren será el nombre por que el que se deberá buscar en el serializableObject al cargar la escena del archivo .lua.
- Cualquier referencia a otros GameObject o Componentes se hará mediante integers que correspondan con el id de dichos elementos.
- Todas las variables deben ser declaradas como publicas.
- Hay una variable dentro de ComponentBase llamada Vdk_type, en ella se debe especificar el modulo en el que se encuentra el componente. Por defecto esta puesto vdk_basic_component.

VARIABLES DE TIPO BASICO

- Estas son las declaraciones mas simples, tan solo se escoge el tipo deseado y se hace una referencia a el en el script. 
- Su valor se inicializara desde el editor puesto que al ser publico aparecerá en el inspector. No obstante se pueden poner algunos valores por defecto en la declaración de la variable.

VARIABLES DE TIPOS INDEXADOS (vector, list, stack...)

- Estas variables tiene dos formatos, los unidimensionales y los multidimensionales.
- Para declarar una variable de estos tipos el usuario debe crear una variable array del subtipo deseado.
- En el caso de los unidimensionales será posible inicializar mediante el editor los distintos apartados del array, por lo que no será necesario especificarlos por medio del script, aunque es posible poner un valor por defecto.
- En el caso de los arrays multidimensionales, estos deberán declararse siguiendo el estilo de c++ ([ ][ ]) en lugar de el de c# ([ , ]).
- Además los arrays multidimensionales solo podrán ser inicializados dentro del script del componente.
- El formato para crear los arrays es el siguiente:
    - ![alt text](img\ejemplosScriptTiposIndexados.png)

    - ![alt text](img\ejemplosEditorTiposIndexados.png)

VARIABLES DE TIPO KEY/VALUE (map, unordered_map)

- Para declarar una variable de este tipo se deberá hacer uso de la clase SerializableDictionary, en la cual mediante templates se declarara el tipo de valor para las keys y el tipo de valor para las variables.
- Este tipo de variable es perfectamente serializable desde el editor. 
- No obstante, si quisiéramos poner valores por defecto seria necesario completar el SerializableDictionary con una instancia de una Lista que sea del tipo de la clase propia PairKeyValue.

VARIABLES DE TIPO STRUCT

- Para declarar una variable de este tipo simplemente dentro del componente debes declarar el struct y después tener una instancia de este como una variable en dicho componente.
- Las variables dentro del struct siguen el mismo formato que hemos visto anteriormente.
- El struct se inicializara desde el editor. Para ello el struct que te crees debe incluir la linea [System.Serializable]. En caso de querer establecer unos valores por defecto, será necesario declarar un constructor en el struct para después inicializarlo con un MyStruct x = new MyStruct()

VARIABLES DE TIPO ENUM
- Para declarar una variable de tipo enum, dentro de la propia clase se definirá el enum, tras lo cual se hará una instancia publica con el valor especifico del enum que deberá de tomar.
- Sera necesario escribir [Serializable] por encima de la declaración del enum para que este aparezca en el editor.

VARIABLES REFERENCIA
- Las variables referencia solo pueden ser para GameObjects o Componentes que hereden de ComponentBase, no pudiendo tener referencias de ningún otro tipo.
- Dichas referencias deben de hacerse teniendo la variable publica, no mediante el uso de SerializeField.

USO DE COMPONENTE

- Para usar un componente simplemente ubícalo en la sección de scripts. Una vez ubicado solamente tienes que arrastrarlo al GameObject especifico y ya estará listo.

GUARDADO DE PREFAB
- Para que un prefab del proyecto sea almacenado dentro del respectivo prefabs.lua sera necesario tener la declaración del prefab dentro de una carpeta llamada **Prefabs** obligatoriamente.

- Dentro de dicha carpeta se pueden generar las subcarpetas y organización que se desee. Además cualquiera otro elemento dentro de dicha carpeta que no sea un prefab será totalmente ignorado en el archivo de guardado.

USO DE VDK_RENDEROBJECT
Este componente del motor es especial ya que para su uso es necesario tener un conversor de .mesh. Para instalarlo seguir los siguientes pasos: 
- Pulsad buscar mesh, una vez seleccionado saldra una opcion para elegir un conversor o descargarlo. Para este ejemplo supondremos que no lo teneis por lo cual pulsad en download.
- Ahora dentro de la pagina debeis descargar el MSVC SDK si usais microsoft. Una vez descargado simplemente necesitaremos dos archivos.
- Para obtener los archivos hay que meterse en la carpeta bin y en ella tomar el OgreXMLConverter.exe y el archivo OgreMain.dll. Una vez localizados los copias.
- Por ultimo debeis añadir ambos archivos en una carpeta dentro del propio unity. Ya con ellos podreis usar el .exe para cargar vuestros mesh eligiendolo como opcion en el paso 1.

*Para más información revisar los simples dentro del plugin*


