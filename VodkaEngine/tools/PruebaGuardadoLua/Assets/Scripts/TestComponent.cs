using System.Collections;
using System.Collections.Generic;
using UnityEngine;
using System;

public class TestComponent : ComponentBase
{

    public float position = 0;

    public double scale = 34.67;

    public float[][] pruebaVector = { new float[]{ 10, 15 }, new float[] { 45, 50 }, new float[] { 6, 11 }};

    public string hola = "Hola";

    //private PairKeyValue<float>[] pruebaMap = { 
    //    new PairKeyValue<float>("ey", 67), 
    //    new PairKeyValue<float>("que", 68), 
    //    new PairKeyValue<float>("tal", 69) 
    //};

    //[System.Serializable] //Hacer el struct serializable
    //public struct MyStruct
    //{
    //    public int myInt;
    //    public float myFloat;
    //    public string myString;
    //}

    //public MyStruct myStructInstance;

}
