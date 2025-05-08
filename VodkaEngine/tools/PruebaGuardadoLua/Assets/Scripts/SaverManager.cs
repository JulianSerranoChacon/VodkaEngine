using System.Collections;
using System.Collections.Generic;
using UnityEngine;
using UnityEngine.SceneManagement;
using UnityEditor;
using System.IO;
using System.Reflection;
using System;
using System.Text;
using UnityEngine.UIElements;
using System.Globalization;
using UnityEditor.PackageManager.UI;
using System.Linq;




//Clase encargada de recorrer la escena, inicializar los GameObjects y Componentes de esta, almacenar la informacion de estos y generar un archivo .lua con dicha informacion
public class SaverManager : EditorWindow
{

    //para settear el size de la ventana solo la primera vez
    private static bool sizeInitialized = false;


    //Lugar donde almacenar el .lua de la escena que se genere
    private static string _scenePath = "Assets/DefaultData/DefaultSave.lua";

    //Lugar donde almacenar el .lua con las definiciones de los prefabs que se usan en el proyecto completo
    private static string _prefabsPath = "Assets/DefaultData/DefaultPrefabsSave.lua";

    //Contador de id para ir asigandoselos a los distintos GameObjects y componentes
    private static int _idIndex = 0;

    //Array con los GameObjects de la escena
    private static List<GameObject> _sceneGameObjects = new List<GameObject>();

    //Array con los prefabs del proyecto
    private static List<GameObject> _proyectPrefabs = new List<GameObject>();



    //Boton que se usa desde el editor, abre la ventana de exportacion
    [MenuItem("VodkaEngine/Exportar escena a Lua")] //Permite llamar al metodo desde el editor, apareciendo el boton en la barra de opciones superior de Unity
    public static void ShowWindow()
    {
        // Obtiene (o crea) y muestra la ventana
        var window = GetWindow<SaverManager>("Exportar a Lua");

        if (!sizeInitialized)
        {
            window.position = new Rect(200, 200, 800, 400);
            sizeInitialized = true;
        }
    }

    //para manejar el comportamiento de la ventana
    private void OnGUI()
    {
        //texto que sale como titulo, arriba de la ventana
        string tituloVentana = "Configuración de exportación";

        //texto a la izquierda de la ruta a la escena
        string textoEscena = "Ruta de la escena:";
        //texto a la izquierda de la ruta a los prefabs
        string textoPrefabs = "Ruta de prefabs:";
        
        //texto en los botones para elegir la ruta
        string textoBotonEditar = "Examinar";

        //texto del boton de abajo, que lanza la creacion de los .lua
        string textoBotonGenerar = "Generar";


        string nombreEscenaActual = SceneManager.GetActiveScene().name;

        //para alinear los textos a la derecha
        GUIStyle rightAlignedTextField;

        rightAlignedTextField = new GUIStyle(EditorStyles.textField);
        rightAlignedTextField.alignment = TextAnchor.MiddleRight;

        // Título de la ventana.
        GUILayout.Label(tituloVentana, EditorStyles.boldLabel);

        // Campo para la ruta de la escena.
        GUILayout.BeginHorizontal();
        _scenePath = EditorGUILayout.TextField(textoEscena, _scenePath,rightAlignedTextField);
        if (GUILayout.Button(textoBotonEditar, GUILayout.MaxWidth(100)))
        {
            // Abre el explorador para seleccionar la ruta de la escena.
            string newPath = EditorUtility.SaveFilePanel("Guardar la escena .lua en...", "Assets/VdkScenes", nombreEscenaActual, "lua");
            if (!string.IsNullOrEmpty(newPath))
            {
                _scenePath = newPath;
            }
        }
        GUILayout.EndHorizontal();



        // Campo para la ruta de los prefabs.
        GUILayout.BeginHorizontal();
        _prefabsPath = EditorGUILayout.TextField(textoPrefabs, _prefabsPath, rightAlignedTextField);
        if (GUILayout.Button(textoBotonEditar, GUILayout.MaxWidth(100)))
        {
            // Abre el explorador para seleccionar la ruta de los prefabs.
            string newPath = EditorUtility.SaveFilePanel("Guardar información de prefabs .lua en...", "Assets/VdkScenes", "vdkPrefabs", "lua");
            if (!string.IsNullOrEmpty(newPath))
            {
                _prefabsPath = newPath;
            }
        }
        GUILayout.EndHorizontal();



        // Botón de generar.
        if (GUILayout.Button(textoBotonGenerar))
        {
            createLuaFile();
        }
    }

  

    /*
     * @brief metodo que realiza la exportacion con las rutas indicadas 
     */
    private static void createLuaFile()
    {
        _idIndex = 0;

        getPrefabs();
        getGameObjects();
        initPrefabs();
        initGameObjectsAndComponents();
        savePrefabsIntoLuaFile();
        saveDataIntoLuaFile();
    }

    //Metodo para tomar todos los GameObjects de la escena
    private static void getGameObjects()
    {
        //Tomamos la escena activa
        Scene scene = SceneManager.GetActiveScene();
        if (!scene.IsValid()) return;

        //Almacenamos unicamente los Root GameObjects, es decir, los que aparecen en el inspector dentro de Scene.
        _sceneGameObjects = scene.GetRootGameObjects().ToList<GameObject>();

        int i = 0;

        while(i < _sceneGameObjects.Count)
        {

            for (int j = 0; j < _sceneGameObjects[i].transform.childCount; j++)
            {
                _sceneGameObjects.Add(_sceneGameObjects[i].transform.GetChild(j).gameObject);
            }

            i++;

        }

    }



    //Metodo para tomar todos los GameObjects del proyecto
    private static void getPrefabs()
    {
        _proyectPrefabs.Clear();

        //Se accede a la carpeta donde se encuentran los prefabs y se busca dicho tipo obtendiendo los GUIDS (Global Unique Identifiers) de los prefabs
        string[] guids = AssetDatabase.FindAssets("t:Prefab", new[] { "Assets/Prefabs" });

        int counter = 0;

        foreach (string guid in guids)
        {
            //Aqui se pasa de guid a path
            string path = AssetDatabase.GUIDToAssetPath(guid);
            
            //Y con dicho path se llega al Prefab y se almacena
            _proyectPrefabs.Add(AssetDatabase.LoadAssetAtPath<GameObject>(path));

            counter++;
        }

        int i = 0;

        while (i < _proyectPrefabs.Count)
        {

            for (int j = 0; j < _proyectPrefabs[i].transform.childCount; j++)
            {
                _proyectPrefabs.Add(_proyectPrefabs[i].transform.GetChild(j).gameObject);
            }

            i++;

        }

    }

    //Asignamos los ids a todos los GameObjects y Components de la escena
    private static void initGameObjectsAndComponents()
    {

        //se va asignando GO a GO y en ellos componente a componente
        foreach(GameObject go in _sceneGameObjects)
        {
            GameObjectInfo goInfo = go.GetComponent<GameObjectInfo>();
            ComponentBase[] components = go.GetComponents<ComponentBase>();

            goInfo.initData(_idIndex);

            _idIndex++;

            foreach(ComponentBase comp in components)
            {
                comp.initData(_idIndex);
                _idIndex++;
            }

        }

    }

    //Se realiza una inicializacion de los prefabs, totalmente identica a la de los GameObjects. Se divide el metodo por claridad
    private static void initPrefabs()
    {

        foreach(GameObject prefab in _proyectPrefabs)
        {
            ComponentBase[] components = prefab.GetComponents<ComponentBase>();
            prefab.GetComponent<GameObjectInfo>().initData(_idIndex);

            _idIndex++;

            foreach(ComponentBase comp in components)
            {
                comp.initData(_idIndex);

                _idIndex++;
            }
        }

    }

    //Inicio y final del archivo .lua y asignacion de la informacion para la creacion del archivo .lua
    private static void saveDataIntoLuaFile()
    {
        //Se hace uso de StringBuilder para una mayor flexibilidad con el espaciado
        StringBuilder sb = new StringBuilder();

        sb.AppendLine("Scene = {");
        sb.AppendLine("    GameObjects = {");

        int i = 0;

        foreach(GameObject go in _sceneGameObjects)
        {
            sb.AppendLine(addGameObjectInfo(go, i));
            i++;
        }

        sb.AppendLine("    }");
        sb.AppendLine("}");

        Debug.Log(sb.ToString());

        File.WriteAllText(_scenePath, sb.ToString());

    }

    //Se almacena en un archivo .lua aparte los datos de los prefabs. Dicha obtencion de datos es exactamente igual a la de la escena.
    private static void savePrefabsIntoLuaFile()
    {

        //Se hace uso de StringBuilder para una mayor flexibilidad con el espaciado
        StringBuilder sb = new StringBuilder();

        sb.AppendLine("Scene = {");
        sb.AppendLine("    GameObjects = {");

        int i = 0;

        foreach (GameObject go in _proyectPrefabs)
        {
            sb.AppendLine(addPrefabInfo(go, i));
            i++;
        }

        sb.AppendLine("    }");
        sb.AppendLine("}");

        Debug.Log(sb.ToString());

        File.WriteAllText(_prefabsPath, sb.ToString());

    }

    //Anyade los datos iniciales de los GO y despues inicia la escritura de los datos de los componentes.
    private static string addGameObjectInfo(GameObject go, int index)
    {

        StringBuilder sb = new StringBuilder();

        GameObjectInfo goInfo = go.GetComponent<GameObjectInfo>();

        sb.AppendLine("        {");
        sb.AppendLine($"           name = \"{goInfo.getName()}\",");
        sb.AppendLine($"           isActive = {goInfo.getActive().ToString().ToLower()},");
        sb.AppendLine($"           id = {goInfo.getId()},");
        sb.AppendLine($"           Components = {{");

        ComponentBase[] components = go.GetComponents<ComponentBase>();

        int i = 0;

        //Recorrido de los componentes para la obtencion de la informacion especifica
        foreach (ComponentBase comp in components)
        {
            sb.AppendLine(getComponentInfo(comp, i, components.Length));
            i++;
        }

        sb.AppendLine("            }");

        if(index == _sceneGameObjects.Count - 1)
        {
            sb.AppendLine("        }");
        }
        else
        {
            sb.AppendLine("        },");
        }
        

        return sb.ToString();

    }
    //Anyade los datos iniciales de los prefabs y despues inicia la escritura de los datos de los componentes.
    private static string addPrefabInfo(GameObject go, int index)
    {

        StringBuilder sb = new StringBuilder();

        GameObjectInfo goInfo = go.GetComponent<GameObjectInfo>();

        sb.AppendLine("        {");
        sb.AppendLine($"           name = \"{goInfo.getName()}\",");
        sb.AppendLine($"           isActive = {goInfo.getActive().ToString().ToLower()},");
        sb.AppendLine($"           id = {goInfo.getId()},");
        sb.AppendLine($"           Components = {{");

        ComponentBase[] components = go.GetComponents<ComponentBase>();

        int i = 0;

        //Recorrido de los componentes para la obtencion de la informacion especifica
        foreach (ComponentBase comp in components)
        {
            sb.AppendLine(getComponentInfo(comp, i, components.Length));
            i++;
        }

        sb.AppendLine("            }");

        if (index == _proyectPrefabs.Count - 1)
        {
            sb.AppendLine("        }");
        }
        else
        {
            sb.AppendLine("        },");
        }


        return sb.ToString();

    }

    //Anyade la informacion de los componentes de un GO concreto
    private static string getComponentInfo(ComponentBase comp, int index, int lenght)
    {

        StringBuilder sb = new StringBuilder();

        //Escritura de la informacion generica de los componentes
        sb.AppendLine("                {");
        sb.AppendLine($"                   className = \"{comp.getClassName()}\",");
        sb.AppendLine($"                   isEnable = {comp.getEnable().ToString().ToLower()},");
        sb.AppendLine($"                   id = {comp.getId()},");
        sb.AppendLine($"                   initializationVariables = {{");

        //Escritura de la informacion de los datos de inicializacion
        sb.AppendLine(GetInitialitationValues(comp));
        sb.AppendLine("                   }");

        if(index == lenght - 1)
        {
            sb.AppendLine("                }");
        }
        else
        {
            sb.AppendLine("                },");
        }
        

        return sb.ToString();

    }

    //Devuelve las variables de inicializacion de un componente concreto
    private static string GetInitialitationValues(object comp)
    {
        //Tomamos el tipo del Componente que queramos guardar
        Type type = comp.GetType();

        //Dado ese tipo nos creamos un FieldInfo[] que consta de todas las variables del tipo que cumplan las Flags establecidas
        FieldInfo[] initVariables = type.GetFields(BindingFlags.Public | BindingFlags.Instance | BindingFlags.FlattenHierarchy);

        StringBuilder sb = new StringBuilder();

        //Recorremos las distintas variables para almacenar su informacion
        for (int i = 0; i < initVariables.Length; ++i)
        {

            //Escribimos el nombre concreto de la variable, diferenciando de si hay que escribir el nombre de la recursion de un struct (sin salto de linea) o si viene de otra variable cualquiera (con
            //salto de linea)
            if (type.IsValueType && !type.IsPrimitive && !type.IsEnum)
            {
                sb.Append($"{{ name = \"{initVariables[i].Name}\", value = ");
            }
            else
            {
                sb.Append($"\n                    {{ name = \"{initVariables[i].Name}\", value = ");
            }

            //Segun el tipo que variable que estemos examinando, se almacenaran sus datos de una forma u otra. Se diferencia principalmente entre:
            /**
             * Tipos indexados: cualquier tipo que incluya un index para acceder a sus elementos (stack, array, vector, list...) 
             * Tipos key/value: cualquier tipo que almacene sus elementos siguiendo el formato de key/value (map, unordered_map...)
             * Referencias a GameObjects
             * Referencias a Componentes
             * Structs: structs
             * Enums: enums
             * Resto de variables: resto de tipos, principalmente tratando los tipos basicos.
             */

            //Trato de tipos indexados
            if (initVariables[i].GetValue(comp) is IEnumerable && !(initVariables[i].GetValue(comp) is string))
            {
                //se castea el valor a un array
                Array indexedVariable = (Array)initVariables[i].GetValue(comp);

                if(indexedVariable.Length > 0)
                {
                    GetValues(indexedVariable, sb, 0, indexedVariable.Length);
                    GetTypes(indexedVariable, sb, 0);
                }
                else
                {
                    Debug.LogWarning("Index " + initVariables[i].Name + " no tiene elementos");

                    sb.Append($"{{ -1 }},");
                    sb.Append($"type0 = \"vector\", type1 = \"int\"");
                }
                
                 
            }
            //Trato de tipos key/value
            else if (initVariables[i].FieldType.IsGenericType && initVariables[i].FieldType.GetGenericTypeDefinition() == typeof(SerializableDictionary<,>))
            {
                //Primero se toma el valor del SerializableDictionary para asi aplicar de nuevo la reflexion, obteniendo la lista en su interior y asi poder iterar sobre ella
                object serializableDict = initVariables[i].GetValue(comp);

                Type dictType = serializableDict.GetType();

                FieldInfo entriesField = dictType.GetField("_entries", BindingFlags.NonPublic | BindingFlags.Instance);

                object entriesList = entriesField.GetValue(serializableDict);

                //Casteo de la lista tomada dentro de SerializableDictionary para que pueda ser tratada como tal
                IList mapVariable = (IList)entriesList;

                if(mapVariable.Count > 0)
                {
                    GetValues(mapVariable, sb, 0, mapVariable.Count);
                    GetTypes(mapVariable, sb, 0);
                }
                else
                {
                    Debug.LogWarning("No se ha inicializado el map " + initVariables[i].Name);

                    sb.Append($"{{ -1 }},");
                    sb.Append($"type0 = \"map\", type1 = \"int\"");
                }
                
            }
            //Referencias a GameObjects
            else if (initVariables[i].FieldType == typeof(GameObject))
            {

                GameObject gameObject = (GameObject)initVariables[i].GetValue(comp);

                GameObjectInfo infoGO = gameObject.GetComponent<GameObjectInfo>();

                sb.Append($" {infoGO.getId()}, type0 = \"int\"");

            }
            //Referencias a Components
            else if(initVariables[i].FieldType.IsSubclassOf(typeof(ComponentBase)))
            {
                ComponentBase compBase = (ComponentBase)initVariables[i].GetValue(comp);
                sb.Append($" {compBase.getId()}, type0 = \"int\"");
            }
            //Structs
            else if (initVariables[i].FieldType.IsValueType && !initVariables[i].FieldType.IsPrimitive && !initVariables[i].FieldType.IsEnum)
            {
                //Se usa la recursion llamando a este mismo metodo para declarar las variables dentro de este.
                sb.Append("{ " + GetInitialitationValues(initVariables[i].GetValue(comp)) + " }, type0 = \"struct\"");

            }
            //Enums
            else if (initVariables[i].FieldType.IsEnum)
            {
                //Casteo a int de los enums
                int intValue = (int)(initVariables[i].GetValue(comp));

                sb.Append($" {intValue}, type0 = \"int\"");

            }
            //Tipos basicos
            else
            {
                if (initVariables[i].FieldType == typeof(string))
                {
                    sb.Append($"\"{initVariables[i].GetValue(comp)}\",");
                }
                else if(initVariables[i].FieldType == typeof(bool))
                {
                    sb.Append($"{initVariables[i].GetValue(comp).ToString().ToLower()},");
                }else if (initVariables[i].FieldType == typeof(float))
                {
                    sb.Append($"{((float)initVariables[i].GetValue(comp)).ToString(CultureInfo.InvariantCulture)},");
                }
                else
                {
                    sb.Append($"{initVariables[i].GetValue(comp)},");
                }
                
                sb.Append($"type0 = \"{FromSystemToCName(initVariables[i].FieldType)}\"");
                   
            }

            //Ultima llave para cerrar, dependiendo de si aun quedan elementos que tratar se pone coma al final o no
            if (initVariables.Length - 1 == i)
            {
                sb.Append("}");
            }
            else
            {
                sb.Append("},");
            }


        }

        return sb.ToString();

    }

    //Se almacenan los datos de las variables tomadas mediante reflexion. Dependiendo del tipo de value se almacenan de una forma u otra 
    private static void GetValues(object value, StringBuilder sb, int index, int length)
    {
        //Bool que indica si nos encontramos ante el ultimo elemento de la iteracion, usado principalmente por tipos indexados y tipos key/value
        bool lastElement = index == length - 1;

        //Se comprueba si el value es una lista para recorrer y tomar el valor de sus elementos
        if (value.GetType().IsGenericType && value.GetType().GetGenericTypeDefinition() == typeof(List<>))
        {

            IList mapVariable = (IList)value;

            index = 0;

            sb.Append("{");

            foreach (object val in mapVariable)
            {

                GetValues(val, sb, index, mapVariable.Count);

                index += 1;
            }

            if (!lastElement)
            {
                sb.Append("}, ");
            }
            else
            {
                sb.Append("} ");
            }

        }
        //Se comprueba en su defecto si el valor es un IEnumerable en cuyo caso se tratara como un array para iterar y obtener la informacion de sus elementos
        else if (value is IEnumerable enumerables && !(value is string))
        {

            Array indexedVariable = (Array)value;

            index = 0;

            sb.Append("{");

            foreach (object val in indexedVariable)
            {

                GetValues(val, sb, index, indexedVariable.Length);

                index += 1;
            }


            sb.Append("}, ");
            


        }
        else if (value.GetType() == typeof(GameObject))
        {

            GameObject gameObject = (GameObject)value;

            GameObjectInfo infoGO = gameObject.GetComponent<GameObjectInfo>();

            Debug.Log(gameObject);
            Debug.Log(infoGO);

            sb.Append($" {infoGO.getId()}");

            if (!lastElement)
            {
                sb.Append(", ");
            }

        }
        else if (value.GetType().IsSubclassOf(typeof(ComponentBase)))
        {
            ComponentBase compBase = (ComponentBase)value;
            sb.Append($" {compBase.getId()}");

            if (!lastElement)
            {
                sb.Append(", ");
            }
        }
        //Se trata como un tipo basico o PairKeyValue
        else
        {
            
            Type type = value.GetType();

            //Si el valor es un PairKeyValue se devuelve su valor incluyendo la key y el value
            if (type.IsGenericType && type.GetGenericTypeDefinition() == typeof(PairKeyValue<,>)) {

                var keyMapField = type.GetField("_key");
                var valueMapField = type.GetField("_value");

                object keyMap = keyMapField.GetValue(value);
                object valueMap = valueMapField.GetValue(value);

                if (!lastElement)
                {
                    sb.Append($"{{ name = \"{keyMap.ToString()}\", value = {valueMap.ToString()}");
                }
                else
                {
                    sb.Append($"{{ name = \"{keyMap.ToString()}\", value = {valueMap.ToString()}");
                }

                if (!lastElement)
                {
                    sb.Append("}, ");
                }
                else
                {
                    sb.Append("} ");
                }

            }
            //En caso de ser un tipo basico solo se devuelve su valor
            else
            {
                if (value.GetType() == typeof(string))
                {
                    sb.Append($" \"{value.ToString()}\" ");
                }
                else if(value.GetType() == typeof(bool))
                {
                    sb.Append($" \"{value.ToString().ToLower()}\" ");
                }
                else if (value.GetType() == typeof(float))
                {
                    sb.Append($"{((float)value).ToString(CultureInfo.InvariantCulture)}");
                }
                else
                {
                    sb.Append($"{value.ToString()}");
                }

                if (!lastElement)
                {
                    sb.Append($",");
                }
            }

        }

        

    }

    //Nos devuelve la informacion de los tipos que conforman la variable adquirida de la reflexion
    private static void GetTypes(object value, StringBuilder sb, int index)
    {

        //Si el valor es una lista se toma como el que valor pasado pertenecia al SerializableDictionary y por tanto es un map. Tras esto se saca el valor de su primer elemento ya
        //que todos tendran el mismo
        if (value.GetType().IsGenericType && value.GetType().GetGenericTypeDefinition() == typeof(List<>))
        {

            sb.Append($"type{index} = \"map\", ");

            IList indexedVariable = (IList)value;

            GetTypes(indexedVariable[0], sb, ++index);

        }
        //Si en un IEnumerable y no una lista se considera que el valor es un vector. Tras esto se obtiene el valor de su primer elemento ya que se considera que todos tendran el mismo.
        else if (value is IEnumerable enumerables && !(value is string))
        {

            sb.Append($"type{index} = \"vector\", ");

            Array indexedVariable = (Array)value;

            GetTypes(indexedVariable.GetValue(0), sb, ++index);

        }
        else if (value.GetType() == typeof(GameObject) || value.GetType().IsSubclassOf(typeof(ComponentBase)))
        {

            sb.Append($"type{index} = \"int\"");

        }
        //En caso de ser un basic value se escribe directamente su valor
        else
        {
            Type type = value.GetType();

            //En casi de ser un PairKeyValue dicho valor se obtiene del value no del key
            if (type.IsGenericType && type.GetGenericTypeDefinition() == typeof(PairKeyValue<,>))
            {

                var valueMapField = type.GetField("_value");

                object valueMap = valueMapField.GetValue(value);

                sb.Append($"type{index} = \"{FromSystemToCName(valueMap.GetType())}\"");

            }
            else
            {
                sb.Append($"type{index} = \"{FromSystemToCName(value.GetType())}\"");
            }
 
        }

    }

    //Conversion de nombre del formato de systema de c# al diminutivo entendido y usado al programar en el lenguaje. Por ejemplo System.Single -> float.
    private static string FromSystemToCName(Type type)
    {
        //Hay tipos que no se asegura que vayan a ser utilizados ya que no hay una declaracion como tal en C#, en caso de que el usuario necesite si o si dichos 
        //tipos debera meterse en el fichero .lua el mismo y hardcodearlos.

        switch(type)
        {
            case Type t when t == typeof(bool): return "bool";
            case Type t when t == typeof(char): return "char";
            case Type t when t == typeof(sbyte): return "sbyte";
            case Type t when t == typeof(byte): return "byte";
            case Type t when t == typeof(char): return "wchar_t"; //No en C#
            case Type t when t == typeof(char): return "char16_t"; //No en C#
            case Type t when t == typeof(char): return "char32_t"; //No en C#
            case Type t when t == typeof(short): return "short";
            case Type t when t == typeof(ushort): return "unsigned short";
            case Type t when t == typeof(int): return "int";
            case Type t when t == typeof(uint): return "unsigned int";
            case Type t when t == typeof(long): return "long";
            case Type t when t == typeof(ulong): return "unsigned long";
            case Type t when t == typeof(long): return "long long"; //No en C#
            case Type t when t == typeof(ulong): return "unsigned long long"; //No en C#
            case Type t when t == typeof(float): return "float";
            case Type t when t == typeof(double): return "double";
            case Type t when t == typeof(decimal): return "long double";
            case Type t when t == typeof(string): return "string";
            default: return type.Name; // Si no está en la lista, usa el nombre original

        }

    }

    //Devuelve un id basado en el contador global que almacena la clase
    public int getId()
    {
        int id = _idIndex;

        _idIndex++;

        return id;
    }
}
