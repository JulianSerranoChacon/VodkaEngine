using System.Collections;
using System.Collections.Generic;
using UnityEngine;
using System.IO;

public class SaverManager : MonoBehaviour
{

    [SerializeField]
    private string _savePath = "Assets/DefaultData/DefaultSave.lua";

    private int _idIndex = 0;

    static private SaverManager _instance;

    static public SaverManager Instance
    {
        get { return _instance; }
    }

    private void Awake()
    {
        _instance = this;
    }

    // Start is called before the first frame update
    void Start()
    {
        
    }

    // Update is called once per frame
    void Update()
    {
        
    }

    private void saveDataIntoLuaFile()
    {

        
    }

    private void addGameObjectInfo(GameObject go, StreamWriter scene)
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