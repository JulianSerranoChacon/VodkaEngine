using UnityEngine;

public class VDK_RenderObject : ComponentBase
{

    [Header ("Ubicacion de la malla")]
    [Tooltip ("Ubicacion de la malla")]
    public string mesh = "";

    [Header("Ubicación del material")]
    [Tooltip("Ubicación del material")]
    public string material = "";
}