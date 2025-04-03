using UnityEditor;
using UnityEngine;

[CustomEditor(typeof(VDKLight))]
public class VDKLightEditor : Editor
{
    private void OnSceneGUI()
    {
        VDKLight light = target as VDKLight;
        
        if (!light.isOn) return;

        // Set up colors
        Color diffuseColor = new Color(light.diffuseColor.red, light.diffuseColor.green, light.diffuseColor.blue);
        Color specularColor = new Color(light.specularColor.red, light.specularColor.green, light.specularColor.blue);
        
        // Draw different gizmos based on light type
        switch (light.lightType)
        {
            case VDKLight.LightType.Point:
                DrawPointLightGizmo(light, diffuseColor);
                break;
            case VDKLight.LightType.Directional:
                DrawDirectionalLightGizmo(light, diffuseColor);
                break;
            case VDKLight.LightType.Spot:
                DrawSpotLightGizmo(light, diffuseColor);
                break;
        }
        
        // Draw common elements
        DrawCommonGizmos(light);
    }
    
    private void DrawPointLightGizmo(VDKLight light, Color color)
    {
        Handles.color = color;
        
        // Draw range sphere
        Handles.DrawWireDisc(light.transform.position, Vector3.up, light.attenuation.range);
        Handles.DrawWireDisc(light.transform.position, Vector3.forward, light.attenuation.range);
        Handles.DrawWireDisc(light.transform.position, Vector3.right, light.attenuation.range);
        
        // Draw intensity indicator
        float intensitySize = light.attenuation.range * light.intensity * 0.2f;
        Handles.SphereHandleCap(0, light.transform.position, Quaternion.identity, intensitySize, EventType.Repaint);
    }
    
    private void DrawDirectionalLightGizmo(VDKLight light, Color color)
    {
        Handles.color = color;
        
        Vector3 position = light.transform.position;
        Vector3 direction = light.transform.forward;
        float size = HandleUtility.GetHandleSize(position) * 5f;
        
        // Draw direction arrow
        Handles.ArrowHandleCap(0, position, Quaternion.LookRotation(direction), size, EventType.Repaint);
        
        // Draw sun-like representation
        Handles.DrawWireDisc(position, direction, size * 0.5f);
        for (int i = 0; i < 8; i++)
        {
            float angle = i * Mathf.PI * 2f / 8f;
            Vector3 rayDir = new Vector3(Mathf.Cos(angle), Mathf.Sin(angle), 0);
            Handles.DrawLine(position, position + rayDir * size * 0.7f);
        }
    }
    
    private void DrawSpotLightGizmo(VDKLight light, Color color)
    {
        Handles.color = color;
        
        Vector3 position = light.transform.position;
        Vector3 direction = light.transform.forward;
        float range = light.attenuation.range;
        
        // Draw outer cone
        float outerAngle = light.spotlightParameters.outerAngle;
        float outerRadius = range * Mathf.Tan(outerAngle * Mathf.Deg2Rad);
        Vector3 endPoint = position + direction * range;
        
        Handles.DrawWireDisc(endPoint, direction, outerRadius);
        Handles.DrawLine(position, endPoint + light.transform.up * outerRadius);
        Handles.DrawLine(position, endPoint + light.transform.right * outerRadius);
        Handles.DrawLine(position, endPoint - light.transform.up * outerRadius);
        Handles.DrawLine(position, endPoint - light.transform.right * outerRadius);
        
        // Draw inner cone
        float innerAngle = light.spotlightParameters.innerAngle;
        if (innerAngle > 0 && innerAngle < outerAngle)
        {
            float innerRadius = range * Mathf.Tan(innerAngle * Mathf.Deg2Rad);
            Handles.color = Color.yellow;
            Handles.DrawWireDisc(endPoint, direction, innerRadius);
        }
        
        // Draw direction indicator
        Handles.ArrowHandleCap(0, position, Quaternion.LookRotation(direction), 
                               HandleUtility.GetHandleSize(position) * 2f, EventType.Repaint);
    }
    
    private void DrawCommonGizmos(VDKLight light)
    {
        // Draw cast shadows indicator
        if (light.castShadows)
        {
            Handles.color = Color.black;
            Handles.Label(light.transform.position + Vector3.up * 0.3f, "Shadows");
        }
        
        // Draw intensity label if not 1.0
        if (light.intensity != 1.0f)
        {
            Handles.color = Color.white;
            Handles.Label(light.transform.position + Vector3.up * 0.5f, $"Intensity: {light.intensity}");
        }
        
        // Draw attenuation info for point and spot lights
        if (light.lightType != VDKLight.LightType.Directional)
        {
            string attenuationInfo = $"Range: {light.attenuation.range}\n" +
                                   $"Const: {light.attenuation.constant}\n" +
                                   $"Linear: {light.attenuation.linear}\n" +
                                   $"Quad: {light.attenuation.quadratic}";
            
            GUIStyle style = new GUIStyle();
            style.normal.textColor = Color.white;
            style.fontSize = 8;
            style.alignment = TextAnchor.UpperLeft;
            
            Handles.Label(light.transform.position + Vector3.up * 0.7f, attenuationInfo, style);
        }
    }
    
    [DrawGizmo(GizmoType.Selected | GizmoType.NonSelected)]
    static void DrawGizmos(VDKLight light, GizmoType gizmoType)
    {
        if (!light.isOn) return;
        
        // Draw a small icon to represent the light when not selected
        if ((gizmoType & GizmoType.NonSelected) != 0)
        {
            Color color = new Color(light.diffuseColor.red, light.diffuseColor.green, light.diffuseColor.blue);
            Gizmos.color = color;
            
            switch (light.lightType)
            {
                case VDKLight.LightType.Point:
                    Gizmos.DrawIcon(light.transform.position, "PointLight Gizmo", true, color);
                    break;
                case VDKLight.LightType.Directional:
                    Gizmos.DrawIcon(light.transform.position, "DirectionalLight Gizmo", true, color);
                    break;
                case VDKLight.LightType.Spot:
                    Gizmos.DrawIcon(light.transform.position, "SpotLight Gizmo", true, color);
                    break;
            }
        }
    }
}