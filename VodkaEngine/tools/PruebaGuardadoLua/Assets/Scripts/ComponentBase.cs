using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class ComponentBase : MonoBehaviour
{

    [SerializeField]
    private string vdk_type = "vdk_basic_components";

    private string _className;

    private bool _isEnable;

    private int _id;

    public void initData(int id)
    {

        _className = "class " + vdk_type + "::" + gameObject.name;
        _isEnable = gameObject.activeSelf;
        _id = id;

    }

}


//TODO: GetID para los serializefield