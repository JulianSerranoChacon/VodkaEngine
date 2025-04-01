using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class ComponentBase : MonoBehaviour
{

    private string _className;

    private bool _isEnable;

    private int _id;

    public void initData(int id)
    {

        _className = gameObject.name;
        _isEnable = gameObject.activeSelf;
        _id = id;

    }

}


//TODO: GetID para los serializefield