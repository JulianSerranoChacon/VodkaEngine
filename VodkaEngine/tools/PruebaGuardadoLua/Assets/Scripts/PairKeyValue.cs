using System;
using System.Collections;
using System.Collections.Generic;
using UnityEngine;

//Clase que almacena una key de tipo cualquiera junto a un valor asignado a dicha key de otro tipo cualquiera
[System.Serializable] //Permite que las variables de la clase puedan ser inicializadas desde el editor
public class PairKeyValue <TKey, TValue>
{
    //key del par
    public TKey _key;

    //valor del par
    public TValue _value;

    //Constructora de la clase
    public PairKeyValue(TKey key, TValue value)
    {
        _key= key;

        _value = value;
    }

}
