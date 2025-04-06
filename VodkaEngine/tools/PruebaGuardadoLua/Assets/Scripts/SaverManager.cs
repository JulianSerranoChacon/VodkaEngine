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

public class SaverManager : SearchableEditorWindow
{

    [SerializeField]
    private static string _savePath = "Assets/DefaultData/DefaultSave.lua";

    private static int _idIndex = 0;

    private static GameObject[] _sceneGameObjects;

    [MenuItem("VodkaEngine/Exportar escena a Lua")]
    private static void createLuaFile()
    {
        //Pedir el path del archivo lua al usuario
        _savePath = EditorUtility.SaveFilePanel("Guardar la escena .lua en...", "Assets/VdkScenes", "vdkScene", "lua");
        getGameObjects();
        initGameObjectsAndComponents();
        saveDataIntoLuaFile();

    }

    private static void getGameObjects()
    {

        Scene scene = SceneManager.GetActiveScene();
        if (!scene.IsValid()) return;

        _sceneGameObjects = scene.GetRootGameObjects();

    }

    private static void initGameObjectsAndComponents()
    {
        _idIndex = 0;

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

    private static void saveDataIntoLuaFile()
    {

        StringBuilder sb = new StringBuilder();

        sb.AppendLine("Scene = {");
        sb.AppendLine("    GameObjects = {");
        
        foreach(GameObject go in _sceneGameObjects)
        {
            sb.AppendLine(addGameObjectInfo(go));
        }

        sb.AppendLine("    }");
        sb.AppendLine("}");

        Debug.Log(sb.ToString());

    }

    private static string addGameObjectInfo(GameObject go)
    {

        StringBuilder sb = new StringBuilder();

        GameObjectInfo goInfo = go.GetComponent<GameObjectInfo>();

        sb.AppendLine("        {");
        sb.AppendLine($"           name = {goInfo.getName()},");
        sb.AppendLine($"           isActive = {goInfo.getActive()},");
        sb.AppendLine($"           id = {goInfo.getId()},");
        sb.AppendLine($"           Components = {{");

        ComponentBase[] components = go.GetComponents<ComponentBase>();

        foreach (ComponentBase comp in components)
        {
            sb.AppendLine(getComponentInfo(comp));
        }

        return sb.ToString();

    }

    private static string getComponentInfo(ComponentBase comp)
    {

        StringBuilder sb = new StringBuilder();

        sb.AppendLine("                {");
        sb.AppendLine($"                   className = {comp.getClassName()},");
        sb.AppendLine($"                   isEnable = {comp.getEnable()},");
        sb.AppendLine($"                   id = {comp.getId()},");
        sb.AppendLine($"                   initializationVariables = {{");
        sb.AppendLine(GetInitialitationValues(comp));
        sb.AppendLine("                }");
        sb.AppendLine("            }");

        return sb.ToString();

    }

    private static string GetInitialitationValues(object comp)
    {

        Type type = comp.GetType();

        FieldInfo[] initVariables = type.GetFields(BindingFlags.Public | BindingFlags.Instance | BindingFlags.FlattenHierarchy);

        StringBuilder sb = new StringBuilder();

        for (int i = 0; i < initVariables.Length; ++i)
        {

            if (type.IsValueType && !type.IsPrimitive && !type.IsEnum)
            {
                sb.Append($"{{ name = {initVariables[i].Name}, values = ");
            }
            else
            {
                sb.Append($"\n                    {{ name = {initVariables[i].Name}, values = ");
            }


            if (initVariables[i].GetValue(comp) is IEnumerable && !(initVariables[i].GetValue(comp) is string))
            {
                Array indexedVariable = (Array)initVariables[i].GetValue(comp);
         
                GetValuesFromVector(indexedVariable, sb, 0, indexedVariable.Length);
                GetTypesFromVector(indexedVariable, sb, 0);
                 
            }
            else if (initVariables[i].FieldType.IsGenericType && initVariables[i].FieldType.GetGenericTypeDefinition() == typeof(SerializableDictionary<,>))
            {

                object serializableDict = initVariables[i].GetValue(comp);

                Type dictType = serializableDict.GetType();

                FieldInfo entriesField = dictType.GetField("entries", BindingFlags.NonPublic | BindingFlags.Instance);

                object entriesList = entriesField.GetValue(serializableDict);

                IList mapVariable = (IList)entriesList;

                GetValuesFromMap(mapVariable, sb, 0, mapVariable.Count);
                GetTypesFromMap(mapVariable, sb, 0);

            }
            else if (initVariables[i].FieldType.IsValueType && !initVariables[i].FieldType.IsPrimitive && !initVariables[i].FieldType.IsEnum)
            {

                sb.Append("{ " + GetInitialitationValues(initVariables[i].GetValue(comp)) + " }, type0 = struct ");

            }
            else
            {

                sb.Append($"{initVariables[i].GetValue(comp)}, type0 = {FromSystemToCName(initVariables[i].FieldType)}");
                   
            }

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

    private static void GetValuesFromVector(object value, StringBuilder sb, int index, int length)
    {

        bool lastElement = index == length - 1;

        if (value is IEnumerable enumerables && !(value is string))
        {
            
            Array indexedVariable = (Array)value;

            index = 0;

            sb.Append("{");

            foreach(object val in indexedVariable)
            {

                GetValuesFromVector(val, sb, index, indexedVariable.Length);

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
        else
        {
            if(!lastElement)
            {
                sb.Append($"{value.ToString()}, ");
            }
            else
            {
                sb.Append($"{value.ToString()}");
            }
            
        }

    }

    private static void GetValuesFromMap(object value, StringBuilder sb, int index, int length)
    {

        bool lastElement = index == length - 1;

        if (value.GetType().IsGenericType && value.GetType().GetGenericTypeDefinition() == typeof(List<>))
        {

            IList mapVariable = (IList)value;

            index = 0;

            sb.Append("{");

            foreach (object val in mapVariable)
            {

                GetValuesFromMap(val, sb, index, mapVariable.Count);

                index += 1;
            }

        }
        else
        {
            
            Type type = value.GetType();

            if (type.IsGenericType && type.GetGenericTypeDefinition() == typeof(PairKeyValue<,>)) {

                var keyMapField = type.GetField("_key");
                var valueMapField = type.GetField("_value");

                object keyMap = keyMapField.GetValue(value);
                object valueMap = valueMapField.GetValue(value);

                if (!lastElement)
                {
                    sb.Append($"{{ name = {keyMap.ToString()}, value = {valueMap.ToString()}");
                }
                else
                {
                    sb.Append($"{{ name = {keyMap.ToString()}, value = {valueMap.ToString()}");
                }

            }   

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

    private static void GetTypesFromVector(object value, StringBuilder sb, int index)
    {

        if (value is IEnumerable enumerables && !(value is string))
        {

            sb.Append($"type{index} = vector, ");

            Array indexedVariable = (Array)value;

            GetTypesFromVector(indexedVariable.GetValue(0), sb, ++index);

        }
        else
        {
            sb.Append($"type{index} = {FromSystemToCName(value.GetType())} ");
        }

    }

    private static void GetTypesFromMap(object value, StringBuilder sb, int index)
    {

        if (value.GetType().IsGenericType && value.GetType().GetGenericTypeDefinition() == typeof(List<>))
        {

            sb.Append($"type{index} = map, ");

            IList indexedVariable = (IList)value;

            GetTypesFromMap(indexedVariable[0], sb, ++index);

        }
        else
        {
            Type type = value.GetType();

            if (type.IsGenericType && type.GetGenericTypeDefinition() == typeof(PairKeyValue<,>))
            {

                var valueMapField = type.GetField("_value");

                object valueMap = valueMapField.GetValue(value);

                sb.Append($"type{index} = {FromSystemToCName(valueMap.GetType())} ");

            }

            
        }

    }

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

    public int getId()
    {
        int id = _idIndex;

        _idIndex++;

        return id;
    }
}
