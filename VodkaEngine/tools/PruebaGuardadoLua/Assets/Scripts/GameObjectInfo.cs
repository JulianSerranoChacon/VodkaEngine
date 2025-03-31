using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class GameObjectInfo : MonoBehaviour
{

    private string _name;

    private int _id;

    private bool _isActive;

    // Start is called before the first frame update
    void Start()
    {

        _name = gameObject.name;

        _isActive = gameObject.activeSelf;

        _id = SaverManager.Instance.getId();
    }

    public string getName()
    {
        return _name;
    }

    public int getId()
    {
        return _id;
    }

    public bool getActive()
    {
        return _isActive;
    }
}

//Getid para los serializefield
