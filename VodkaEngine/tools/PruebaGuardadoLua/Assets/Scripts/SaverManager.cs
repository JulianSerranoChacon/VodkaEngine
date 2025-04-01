using System.Collections;
using System.Collections.Generic;
using UnityEngine;
using UnityEngine.SceneManagement;
using UnityEditor;
using System.IO;

public class SaverManager : Editor
{

    [SerializeField]
    private string _savePath = "Assets/DefaultData/DefaultSave.lua";

    private static int _idIndex = 0;

    private static GameObject[] _sceneGameObjects;




    [MenuItem("VodkaEngine/Exportar escena a Lua")]
    private static void createLuaFile()
    {

        getGameObjects();
        initGameObjectsAndComponents();
        testGetId();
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

    private static void testGetId()
    {

        Debug.Log(_sceneGameObjects[0].GetComponent<GameObjectInfo>().getId());

    }

    private static void saveDataIntoLuaFile()
    {

        string luaSave = @"Scene = {
            GameObjects = {
            ";

        string testGO = @"{
                name = ""Something"",
                isActive = true,
                id = 0,
            }
        ";

        string result = luaSave + testGO;

        Debug.Log(result);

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

        return gameObjectInfo;

    }

    public int getId()
    {
        int id = _idIndex;

        _idIndex++;

        return id;
    }
}


//TODO traduccion a lua