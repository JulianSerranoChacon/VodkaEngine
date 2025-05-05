using UnityEngine;

public class VDK_ImageComponent : ComponentBase
{
    [Header("Posición X de la imagen")]
    [Tooltip("Posición X de la imagen")]
    public float posX = 0;

    [Header("Posición Y de la imagen")]
    [Tooltip("Posición Y de la imagen")]
    public float posY = 0;
    
    [Header("Ancho de la imagen")]
    [Tooltip("Ancho de la imagen")]
    public float width = 0;
    
    [Header("Alto de la imagen")]
    [Tooltip("Alto de la imagen")]
    public float height = 0;

    [Header("Nombre de la imagen")]
    [Tooltip("Nombre de la imagen")]
    public string name = "";

    [Header("Nombre del material de la imagen")]
    [Tooltip("Nombre del material de la imagen")]
    public string material = "";


}
