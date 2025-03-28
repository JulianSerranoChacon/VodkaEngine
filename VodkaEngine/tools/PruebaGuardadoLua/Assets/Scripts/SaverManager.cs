using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class SaverManager : MonoBehaviour
{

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

    public int getId()
    {
        int id = _idIndex;

        _idIndex++;

        return id;
    }
}


//TODO traduccion a lua