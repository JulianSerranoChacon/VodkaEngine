using UnityEngine;


public class VDK_SoundEmitter : ComponentBase
{
    [Header("Audio Clip")]
    [Tooltip("Audio clip to play")]
    public string audioClip;
    [Header("Audio ID")]
    [Tooltip("Audio ID for the audio clip")]
    public int audioID = 0;
    
    [Header("Distancia mínima")]
    [Tooltip("Minimum distance for the sound to be heard")]
    public float minDistance = 1f;

    [Header("Distancia máxima")]
    [Tooltip("Maximum distance for the sound to be heard")]
    public float maxDistance = 100f;

    [Header("SoundGroup")]
    [Tooltip("SoundGroup to which the sound belongs")]
    public int soundGroup = 0;

    [Header("Reproducción en Awake")]
    [Tooltip("Play the sound on awake")]
    public bool playOnAwake = false;

    [Header("Bucle")]
    [Tooltip("Loop the sound")]
    public bool loop = false;

    [Header("Pausado")]
    [Tooltip("Keep the audio paused")]
    public bool paused = false;
}