using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class PairKeyValue <T> : MonoBehaviour
{
    public string _key;

    public T _value;

    public PairKeyValue(string key, T value)
    {
        _key= key;

        _value = value;
    }
}
