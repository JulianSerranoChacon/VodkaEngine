using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class ComponentBase : MonoBehaviour
{

    //Posiblemente haya que ampliarlo para poner el nombre completo
    [SerializeField]
    private string vdk_type = "vdk_basic_components";

    protected string[] _initVarNames;

    protected string[] _initVarValues;

    protected string[] _initVarTypes;

    private string _className;

    private bool _isEnable;

    private int _id;



    public virtual void initData(int id)
    {

        _className = "class " + vdk_type + "::" + this.name;
        _isEnable = gameObject.activeSelf;
        _id = id;

    }

    public string getClassName()
    {
        return _className;
    }

    public bool getEnable()
    {
        return _isEnable;
    }

    public int getId()
    {
        return _id;
    }

    public string[] getVarNames()
    {
        return _initVarNames;
    }

    public string[] getVarValues()
    {
        return _initVarValues;
    }

    public string[] getVarTypes()
    {
        return _initVarTypes;
    }
}
