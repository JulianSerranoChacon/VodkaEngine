using System.Collections;
using System.Collections.Generic;
using System.Security.Cryptography;
using UnityEngine;

public class VDK_LightComponent : ComponentBase
{

    // Enum del tipo de luz
    [System.Serializable]
    public enum LightType
    {
        Point,
        Directional,
        Spot
    }
    // Estructura para el color RGB
    [System.Serializable]
    public struct RGBColor
    {
        public float red;
        public float green;
        public float blue;
    }
    // Estructura para la atenuación de la luz
    [System.Serializable]
    public struct Attenuation
    {
        public float range;
        public float constant;
        public float linear;
        public float quadratic;
    }
    // Estructura para los parámetros de la luz foco
    [System.Serializable]
    public struct SpotLightParameters
    {
        public float innerAngle;
        public float outerAngle;
        public float angleAttenuation;
    }

    [Header("Tipo de luz")]
    [Tooltip("Tipo de luz: Point, Directional, Spot")]
    public LightType lightType = LightType.Point;
    [Header("Atenuación de la luz")]
    [Tooltip("Alcance y fede-out de la luz")]
    public Attenuation attenuation = new Attenuation { range = 10, constant = 1, linear = 0.09f, quadratic = 0.032f };
    [Header("Dirección de la luz")]
    [Tooltip("Dirección de la luz")]
    public float[] direction = new float[3] { 1, 1, 1 };
    
    [Header("Color de la luz")]
    [Tooltip("Color de difusión de la luz")]
    public RGBColor diffuseColor = new RGBColor { red = 1, green = 1, blue = 1 };
    [Tooltip("Color especular de la luz")]
    public RGBColor specularColor = new RGBColor { red = 1, green = 1, blue = 1 };
    //Solo sirve para la luz Spot
    [Header("Parámetros de la luz Spot")]
    [Tooltip("Parámetros de la luz Spot")]
    public SpotLightParameters spotlightParameters = new SpotLightParameters { innerAngle = 30, outerAngle = 60, angleAttenuation = 1 };

    [Header("Estado de la luz")]
    [Tooltip("Estado de la luz")]
    public bool isOn = true;
    [Header("Sombras")]
    [Tooltip("Si la luz proyecta sombras")]
    public bool castShadows = true;
    [Space(20)]
    
    [Header("(opcional) Intensidad de la luz HDR")]
    [Tooltip("Intensidad de la luz HDR")]
    public float intensity = 1.0f;




}