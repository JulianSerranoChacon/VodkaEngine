using System;
using UnityEngine;


public class VDKRigidbody : ComponentBase
{
    [Serializable]
    public enum RigidbodyType
    {
        Static,
        Dynamic
    }

    [Tooltip("Tipo de Rigidbody")]
    [Header("Tipo de Rigidbody")]
    public RigidbodyType rigidbodyType = RigidbodyType.Dynamic;
    [Header("Masa del Rigidbody")]
    public float mass = 1;
  
    
    

}
