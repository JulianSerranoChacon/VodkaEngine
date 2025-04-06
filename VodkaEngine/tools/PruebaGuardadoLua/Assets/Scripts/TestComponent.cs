using System.Collections;
using System.Collections.Generic;
using UnityEngine;
using System;

//Componente de prueba para testear el SaverManager
public class TestComponent : ComponentBase
{

    //public float position = 0;

    //public double scale = 34.67;

    public float[][] testVector = { new float[] { 10, 15 }, new float[] { 45, 50 }, new float[] { 6, 11 } };

    //public string hola = "Hola";

    public SerializableDictionary<string, float> testMap;

    [System.Serializable] //Hacer el struct serializable
    public struct MyStruct
    {
        public int myInt;
        public float myFloat;
        public string myString;
    }

    public MyStruct myStructInstance;

}
