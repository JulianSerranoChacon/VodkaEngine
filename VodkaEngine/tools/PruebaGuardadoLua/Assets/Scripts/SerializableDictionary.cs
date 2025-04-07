using System.Collections;
using System.Collections.Generic;
using UnityEngine;

//Clase que almacena una lista de la clase de pares creada por nosotros. Esta permite simular un diccionario que pueda ser inicializado desde el inspector
[System.Serializable]//Permite que la clase sea inicializada desde el inspector
public class SerializableDictionary<TKey, Tvalue>
{
    //Lista de pares key/value
    [SerializeField]
    private List<PairKeyValue<TKey, Tvalue>> _entries = new();

    public SerializableDictionary(List<PairKeyValue<TKey, Tvalue>> entries)
    {
        _entries = entries;
    }

}
