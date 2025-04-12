using UnityEditor;
using UnityEngine;

[CustomEditor(typeof(VDK_LightComponent))]
public class VDKLightEditor : Editor
{
    public override void OnInspectorGUI()
    {
        var light = (VDK_LightComponent)target;

        // Draw the light type enum
        light.lightType = (VDK_LightComponent.LightType)EditorGUILayout.EnumPopup("Light Type", light.lightType);

        // Draw common fields that appear for all light types
        EditorGUILayout.Space();
        EditorGUILayout.LabelField("Atenuación", EditorStyles.boldLabel);
        light.attenuation.range = EditorGUILayout.FloatField("Range", light.attenuation.range);
        light.attenuation.constant = EditorGUILayout.FloatField("Constant", light.attenuation.constant);
        light.attenuation.linear = EditorGUILayout.FloatField("Linear", light.attenuation.linear);
        light.attenuation.quadratic = EditorGUILayout.FloatField("Quadratic", light.attenuation.quadratic);

        EditorGUILayout.Space();
        EditorGUILayout.LabelField("Target", EditorStyles.boldLabel);
        // Display target position as Vector3 field
        Vector3 pointingAt = new Vector3(light.direction[0], light.direction[1], light.direction[2]);
        pointingAt = EditorGUILayout.Vector3Field("Pointing At", pointingAt);
        light.direction[0] = pointingAt.x;
        light.direction[1] = pointingAt.y;
        light.direction[2] = pointingAt.z;

        EditorGUILayout.Space();
        EditorGUILayout.LabelField("Color", EditorStyles.boldLabel);
        light.diffuseColor.red = EditorGUILayout.FloatField("Diffuse Red", light.diffuseColor.red);
        light.diffuseColor.green = EditorGUILayout.FloatField("Diffuse Green", light.diffuseColor.green);
        light.diffuseColor.blue = EditorGUILayout.FloatField("Diffuse Blue", light.diffuseColor.blue);

        light.specularColor.red = EditorGUILayout.FloatField("Specular Red", light.specularColor.red);
        light.specularColor.green = EditorGUILayout.FloatField("Specular Green", light.specularColor.green);
        light.specularColor.blue = EditorGUILayout.FloatField("Specular Blue", light.specularColor.blue);

        // Only show spotlight parameters if light type is Spot
        if (light.lightType == VDK_LightComponent.LightType.Spot)
        {
            EditorGUILayout.Space();
            EditorGUILayout.LabelField("Parámetros del Spotlight", EditorStyles.boldLabel);
            light.spotlightParameters.innerAngle = EditorGUILayout.FloatField("Inner Angle", light.spotlightParameters.innerAngle);
            light.spotlightParameters.outerAngle = EditorGUILayout.FloatField("Outer Angle", light.spotlightParameters.outerAngle);
            light.spotlightParameters.angleAttenuation = EditorGUILayout.FloatField("Angle Attenuation", light.spotlightParameters.angleAttenuation);
        }

        // Draw remaining common fields
        EditorGUILayout.Space();
        EditorGUILayout.LabelField("Estado", EditorStyles.boldLabel);
        light.isOn = EditorGUILayout.Toggle("Is On", light.isOn);
        light.castShadows = EditorGUILayout.Toggle("Cast Shadows", light.castShadows);

        EditorGUILayout.Space();
        EditorGUILayout.LabelField("Intensidad HDR", EditorStyles.boldLabel);
        light.intensity = EditorGUILayout.FloatField("Intensity", light.intensity);

        // Save any changes made to the script
        if (GUI.changed)
        {
            EditorUtility.SetDirty(light);
        }
    }

    private void OnSceneGUI()
    {
        VDK_LightComponent light = target as VDK_LightComponent;
        
        if (!light.isOn) return;

        // Set up colors
        Color diffuseColor = new Color(light.diffuseColor.red, light.diffuseColor.green, light.diffuseColor.blue);
        Color specularColor = new Color(light.specularColor.red, light.specularColor.green, light.specularColor.blue);
        
        // Get target position from direction array
        Vector3 targetPosition = new Vector3(light.direction[0], light.direction[1], light.direction[2]);
        
        // Draw target position handle
        EditorGUI.BeginChangeCheck();
        targetPosition = Handles.PositionHandle(targetPosition, Quaternion.identity);
        if (EditorGUI.EndChangeCheck())
        {
            Undo.RecordObject(light, "Change Light Target Position");
            light.direction[0] = targetPosition.x;
            light.direction[1] = targetPosition.y;
            light.direction[2] = targetPosition.z;
        }
        
        // Draw line from light to target
        Handles.color = Color.yellow;
        Handles.DrawDottedLine(light.transform.position, targetPosition, 5f);
        
        // Draw different gizmos based on light type
        switch (light.lightType)
        {
            case VDK_LightComponent.LightType.Point:
                DrawPointLightGizmo(light, diffuseColor);
                break;
            case VDK_LightComponent.LightType.Directional:
                DrawDirectionalLightGizmo(light, targetPosition, diffuseColor);
                break;
            case VDK_LightComponent.LightType.Spot:
                DrawSpotLightGizmo(light, targetPosition, diffuseColor);
                break;
        }
        
        // Draw common elements
        DrawCommonGizmos(light);
    }
    
    private void DrawPointLightGizmo(VDK_LightComponent light, Color color)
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
    
    private void DrawDirectionalLightGizmo(VDK_LightComponent light, Vector3 targetPosition, Color color)
    {
        Handles.color = color;
        
        Vector3 position = light.transform.position;
        Vector3 direction = (targetPosition - position).normalized;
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
    
    private void DrawSpotLightGizmo(VDK_LightComponent light, Vector3 targetPosition, Color color)
    {
        Handles.color = color;
        
        Vector3 position = light.transform.position;
        Vector3 direction = (targetPosition - position).normalized;
        float range = light.attenuation.range;
        
        // Calculate end point and radius
        float outerAngle = light.spotlightParameters.outerAngle;
        float outerRadius = range * Mathf.Tan(outerAngle * Mathf.Deg2Rad);
        Vector3 endPoint = position + direction * range;
        
        // Create a rotation that points in our light's direction
        Quaternion rotation = Quaternion.LookRotation(direction);
        
        // Draw the end circle
        Handles.DrawWireDisc(endPoint, direction, outerRadius);
        
        // Draw connecting lines from position to circle edge
        Vector3[] circlePoints = new Vector3[8];
        for (int i = 0; i < 8; i++)
        {
            float angle = i * Mathf.PI * 2f / 8f;
            Vector3 circlePoint = endPoint + rotation * new Vector3(Mathf.Cos(angle), Mathf.Sin(angle), 0) * outerRadius;
            circlePoints[i] = circlePoint;
            Handles.DrawLine(position, circlePoint);
        }
        
        // Draw inner cone if applicable
        float innerAngle = light.spotlightParameters.innerAngle;
        if (innerAngle > 0 && innerAngle < outerAngle)
        {
            float innerRadius = range * Mathf.Tan(innerAngle * Mathf.Deg2Rad);
            Handles.color = Color.yellow;
            Handles.DrawWireDisc(endPoint, direction, innerRadius);
            
            // Draw connecting lines for inner cone
            for (int i = 0; i < 4; i++)
            {
                float angle = i * Mathf.PI * 2f / 4f;
                Vector3 innerCirclePoint = endPoint + rotation * new Vector3(Mathf.Cos(angle), Mathf.Sin(angle), 0) * innerRadius;
                Handles.DrawLine(position, innerCirclePoint);
            }
        }
    }
        
    private void DrawCommonGizmos(VDK_LightComponent light)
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
            Handles.Label(light.transform.position + Vector3.up * 0.5f, $"Intensity: {light.intensity:F2}");
        }
        
        // Draw attenuation info for point and spot lights
        if (light.lightType != VDK_LightComponent.LightType.Directional)
        {
            string attenuationInfo = $"Range: {light.attenuation.range:F2}\n" +
                                  $"Const: {light.attenuation.constant:F2}\n" +
                                  $"Linear: {light.attenuation.linear:F3}\n" +
                                  $"Quad: {light.attenuation.quadratic:F3}";
            
            GUIStyle style = new GUIStyle();
            style.normal.textColor = Color.white;
            style.fontSize = 8;
            style.alignment = TextAnchor.UpperLeft;
            
            Handles.Label(light.transform.position + Vector3.up * 0.7f, attenuationInfo, style);
        }
    }
    
    [DrawGizmo(GizmoType.Selected | GizmoType.NonSelected)]
    static void DrawGizmos(VDK_LightComponent light, GizmoType gizmoType)
    {
        if (!light.isOn) return;
        
        // Draw a small icon to represent the light when not selected
        if ((gizmoType & GizmoType.NonSelected) != 0)
        {
            Color color = new Color(light.diffuseColor.red, light.diffuseColor.green, light.diffuseColor.blue);
            Gizmos.color = color;
            
            switch (light.lightType)
            {
                case VDK_LightComponent.LightType.Point:
                    Gizmos.DrawIcon(light.transform.position, "PointLight Gizmo", true, color);
                    break;
                case VDK_LightComponent.LightType.Directional:
                    Gizmos.DrawIcon(light.transform.position, "DirectionalLight Gizmo", true, color);
                    break;
                case VDK_LightComponent.LightType.Spot:
                    Gizmos.DrawIcon(light.transform.position, "SpotLight Gizmo", true, color);
                    break;
            }
        }
    }
}