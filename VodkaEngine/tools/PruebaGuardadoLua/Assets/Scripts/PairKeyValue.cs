using System;
using System.Collections;
using System.Collections.Generic;
using UnityEngine;

[Serializable]
public class PairKeyValue <T>
{
    public string _key;

    public T _value;

    public PairKeyValue(string key, T value)
    {
        _key= key;

        _value = value;
    }
}
