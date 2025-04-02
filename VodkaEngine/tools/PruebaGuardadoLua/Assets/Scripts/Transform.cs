using System.Collections;
using System.Collections.Generic;
using System.Security.Cryptography;
using UnityEngine;

public class Transform : ComponentBase
{

    //Crear aqui serializables para inicializalos en el init para asi poder escribir las cosas desde el editor evitando usar C#
    [SerializeField]
    private string[] _initVarNamesUnique;

    [SerializeField]
    private string[] _initVarValuesUnique;

    [SerializeField]
    private string[] _initVarTypesUnique;

    public override void initData(int id)
    {
        base.initData(id);

        _initVarNames = _initVarNamesUnique;
        _initVarValues = _initVarValuesUnique;
        _initVarTypes= _initVarTypesUnique;
    }

}
