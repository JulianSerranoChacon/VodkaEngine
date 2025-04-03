using System.Collections;
using System.Collections.Generic;
using System.Security.Cryptography;
using UnityEngine;

public class Light : ComponentBase
{

// Enum del tipo de luz
    public enum LightType
    {
        Point,
        Directional,
        Spot
    }
// Estructura para el color RGB
    public struct RGBColor
    {
        public float r;
        public float g;
        public float b;
    }
// Estructura para la atenuación de la luz
    public struct Attenuation
    {
        public float range;
        public float constant;
        public float linear;
        public float quadratic;
    }
// Estructura para los parámetros de la luz puntual
    public struct SpotLightParameters
    {
        public float innerAngle;
        public float outerAngle;
        public float angleAttenuation;
    }
[SerializeField]
[Header("Propiedades de la Luz")]
    [Tooltip("Tipo de luz: Point, Directional, Spot")]
    public LightType lightType = LightType.Point;
    [Tooltip("Intensidad de la luz")]
    public Attenuation attenuation = new Attenuation { range = 10, constant = 1, linear = 0.09f, quadratic = 0.032f };
    [Tooltip("Dirección de la luz")]
    public Vector3 direction = new Vector3(0, 0, 0);
    [Tooltip("Color de difusión de la luz")]
    public RGBColor diffuseColor = new RGBColor { r = 1, g = 1, b = 1 };
    [Tooltip("Color especular de la luz")]
    public RGBColor specularColor = new RGBColor { r = 1, g = 1, b = 1 };
    //Solo activar si la luz es Spot
    [ConditionalField("lightType", LightType.Spot)]
    [Tooltip("Parámetros de la luz Spot")]
    public SpotLightParameters spotLightParams = new SpotLightParameters { innerAngle = 30, outerAngle = 60, angleAttenuation = 1 };
    public bool isOn = true;
    public bool castShadows = true;




}