using System;
using System.Collections;
using System.Collections.Generic;
using UnityEngine;

[System.Serializable]
public class PairKeyValue <TKey, TValue>
{
    public TKey _key;

    public TValue _value;

    public PairKeyValue(TKey key, TValue value)
    {
        _key= key;

        _value = value;
    }

}
