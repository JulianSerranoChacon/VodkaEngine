using System.Collections;
using System.Collections.Generic;
using UnityEngine;

[System.Serializable]
public class SerializableDictionary<TKey, Tvalue>
{

    [SerializeField]
    public List<PairKeyValue<TKey, Tvalue>> entries = new();

}
