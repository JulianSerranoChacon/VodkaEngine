using System.Collections;
using System.Collections.Generic;
using UnityEngine;
using UnityEngine.SceneManagement;
using UnityEditor;

public class SaverManager : Editor
{

    [SerializeField]
    private string _savePath = "Assets/DefaultData/DefaultSave.lua";

    private int _idIndex = 0;

    private GameObject[] _sceneParentObjects;

    [MenuItem("VodkaEngine/getGameObject")]
    private static void getGameObjects()
    {

        Scene scene = SceneManager.GetActiveScene();
        if (!scene.IsValid()) return;

        GameObject[] objetos = scene.GetRootGameObjects();

        objetos[0].GetComponent<GameObjectInfo>().getHola();

    }

    private void getChildGameObjects()
    {
        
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