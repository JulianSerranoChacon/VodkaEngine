using UnityEngine;


public class VDK_CameraComponent : ComponentBase
{
    [Header("Nombre de la camera")]
    [Tooltip("Name of the camera")]
    public string cameraName = "MainCamera";

    [Header("FOV de la cámara")]
    [Tooltip("Field of View of the camera")]
    public float fieldOfView = 60f;

    [Header("Ratio de Aspecto de la cámara")]
    [Tooltip("Aspect ratio of the camera")]
    public float aspectRatio = 16f / 9f;
    
    [Header("Distancia de corte cercana")]
    [Tooltip("Near clipping distance")]
    public float nearClipDistance = 0.1f;

    [Header("Distancia de corte lejana")]
    [Tooltip("Far clipping  distance")]
    public float farClipDistance = 1000f;
}