using UnityEngine;


public class VDKCamera : ComponentBase
{
    [Header("Camera Settings")]
    [Tooltip("Field of View of the camera")]
    public float fieldOfView = 60f;
    
    [Tooltip("Aspect ratio of the camera")]
    public float aspectRatio = 16f / 9f;
    
    [Tooltip("Near clipping distance")]
    public float nearClipDistance = 0.1f;
    
    [Tooltip("Far clipping  distance")]
    public float farClipDistance = 1000f;
}