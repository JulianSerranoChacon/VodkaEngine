using System.Collections;
using System.Collections.Generic;
using UnityEngine;
using UnityEngine.SceneManagement;
using UnityEditor;

public class SaverManager : EditorWindow
{

    [SerializeField]
    private string _savePath = "Assets/DefaultData/DefaultSave.lua";

    private int _idIndex = 0;

    private GameObject[] _sceneParentObjects;

    [MenuItem("Herramientas/Recorrer Escena")]
    public static void MostrarVentana()
    {
        GetWindow<SaverManager>("Recorrer Escena");
    }

    private void OnGUI()
    {
        if (GUILayout.Button("Recorrer Objetos"))
        {
            getGameObjects();
        }
    }

    private static void getGameObjects()
    {

        Debug.Log("Hola desde Estatico");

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