using System.Collections;
using System.Collections.Generic;
using UnityEngine;
using UnityEngine.SceneManagement;
using UnityEditor;
using System.IO;
using System.Reflection;
using System;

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

        string luaSave = @"Scene = {
            GameObjects = {
            ";

        
        foreach(GameObject go in _sceneGameObjects)
        {
            luaSave += addGameObjectInfo(go);
        }

        luaSave += @"}

        }";

        Debug.Log(luaSave);

    }

    private static string addGameObjectInfo(GameObject go)
    {
        GameObjectInfo goInfo = go.GetComponent<GameObjectInfo>();

        string gameObjectInfo = $@"{{ 
            name = {goInfo.getName()},
            isActive = {goInfo.getActive()},
            id = {goInfo.getId()},
            
            Components = {{
        ";

        ComponentBase[] components = go.GetComponents<ComponentBase>();

        foreach (ComponentBase comp in components)
        {

            Type type = comp.GetType();

            FieldInfo[] fields = type.GetFields(BindingFlags.Public| BindingFlags.Instance);

            gameObjectInfo += getComponentInfo(comp, fields);

        }

        return gameObjectInfo;

    }

    private static string getComponentInfo(ComponentBase comp, FieldInfo[] initVariables)
    {

        string componentInfo = $@"{{

            className = {comp.getClassName()},
            isEnable = {comp.getEnable()},
            id = {comp.getId()},
            initializationVariables = {{
        ";

        for(int i = 0; i < initVariables.Length; ++i)
        {

            componentInfo += $"\n {{ name = {initVariables[i].Name}, values = {initVariables[i].GetValue(comp)}, type0 = {initVariables[i].FieldType} }};";

        }

        componentInfo += @"}

        }";

        return componentInfo;

    }

    private string FromSystemToCName(Type type)
    {
        string result = "";

        switch(type)
        {

            case Type t when t == typeof(int):
                result = "int";
                break;

        }

        return result;

    }

    public int getId()
    {
        int id = _idIndex;

        _idIndex++;

        return id;
    }
}
