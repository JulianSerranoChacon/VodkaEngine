using System.Collections;
using System.Collections.Generic;
using UnityEngine;
using UnityEngine.SceneManagement;
using UnityEditor;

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

    private void saveDataIntoLuaFile()
    {


    }

    private void addGameObjectInfo()
    {

    }

    public int getId()
    {
        int id = _idIndex;

        _idIndex++;

        return id;
    }
}


//TODO traduccion a lua