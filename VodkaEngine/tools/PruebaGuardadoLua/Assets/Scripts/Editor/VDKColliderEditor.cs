using UnityEditor;
using UnityEngine;

[CustomEditor(typeof(VDK_Collider))]
public class VDKColliderEditor : Editor
{
    SerializedProperty namespaceProp;
    SerializedProperty isTriggerProp;
    SerializedProperty colliderTypeProp;
    SerializedProperty materialProp;
    SerializedProperty boxColliderProp;
    SerializedProperty sphereColliderRadiusProp;
    SerializedProperty capsuleColliderProp;
    SerializedProperty collisionLayerProp;

    private void OnEnable()
    {
        // Get all serialized properties
        namespaceProp = serializedObject.FindProperty("_compNamespace");
        isTriggerProp = serializedObject.FindProperty("isTrigger");
        colliderTypeProp = serializedObject.FindProperty("colliderType");
        materialProp = serializedObject.FindProperty("material");
        boxColliderProp = serializedObject.FindProperty("boxCollider");
        sphereColliderRadiusProp = serializedObject.FindProperty("sphereColliderRadius");
        capsuleColliderProp = serializedObject.FindProperty("capsuleCollider");
        collisionLayerProp = serializedObject.FindProperty("collisionLayer");
    }

    public override void OnInspectorGUI()
    {
        serializedObject.Update();
        
        // Draw ComponentBase properties
        EditorGUILayout.Space();
        EditorGUILayout.LabelField("Component Base", EditorStyles.boldLabel);
        EditorGUILayout.PropertyField(namespaceProp, new GUIContent("Namespace"));
        
        // Draw collider properties
        EditorGUILayout.PropertyField(isTriggerProp, new GUIContent("Is Trigger"));
        EditorGUILayout.PropertyField(colliderTypeProp, new GUIContent("Collider Type"));

        // Draw material parameters
        EditorGUILayout.Space();
        EditorGUILayout.LabelField("Material", EditorStyles.boldLabel);
        EditorGUILayout.PropertyField(materialProp.FindPropertyRelative("staticFriction"), new GUIContent("Static Friction"));
        EditorGUILayout.PropertyField(materialProp.FindPropertyRelative("dynamicFriction"), new GUIContent("Dynamic Friction"));
        EditorGUILayout.PropertyField(materialProp.FindPropertyRelative("restitution"), new GUIContent("Restitution"));

        // Draw collider-specific parameters
        switch ((VDK_Collider.ColliderType)colliderTypeProp.enumValueIndex)
        {
            case VDK_Collider.ColliderType.Box:
                EditorGUILayout.Space();
                EditorGUILayout.LabelField("Box Collider", EditorStyles.boldLabel);
                EditorGUILayout.PropertyField(boxColliderProp.FindPropertyRelative("sizeX"), new GUIContent("Size X"));
                EditorGUILayout.PropertyField(boxColliderProp.FindPropertyRelative("sizeY"), new GUIContent("Size Y"));
                EditorGUILayout.PropertyField(boxColliderProp.FindPropertyRelative("sizeZ"), new GUIContent("Size Z"));
                break;

            case VDK_Collider.ColliderType.Sphere:
                EditorGUILayout.Space();
                EditorGUILayout.LabelField("Sphere Collider", EditorStyles.boldLabel);
                EditorGUILayout.PropertyField(sphereColliderRadiusProp, new GUIContent("Radius"));
                break;

            case VDK_Collider.ColliderType.Capsule:
                EditorGUILayout.Space();
                EditorGUILayout.LabelField("Capsule Collider", EditorStyles.boldLabel);
                EditorGUILayout.PropertyField(capsuleColliderProp.FindPropertyRelative("radius"), new GUIContent("Radius"));
                EditorGUILayout.PropertyField(capsuleColliderProp.FindPropertyRelative("halfHeight"), new GUIContent("Half Height"));
                break;
        }

        EditorGUILayout.Space();
        EditorGUILayout.PropertyField(collisionLayerProp, new GUIContent("Collision Layer"));

        // Apply changes
        serializedObject.ApplyModifiedProperties();
    }

    private void OnSceneGUI()
    {
        VDK_Collider collider = target as VDK_Collider;
        if (collider == null) return;

        // Set up colors
        Color colliderColor = collider.isTrigger ? new Color(0.5f, 0.5f, 1f) : Color.green;

        // Draw different gizmos based on collider type
        switch (collider.colliderType)
        {
            case VDK_Collider.ColliderType.Box:
                DrawBoxColliderGizmo(collider, colliderColor);
                break;
            case VDK_Collider.ColliderType.Sphere:
                DrawSphereColliderGizmo(collider, colliderColor);
                break;
            case VDK_Collider.ColliderType.Capsule:
                DrawCapsuleColliderGizmo(collider, colliderColor);
                break;
        }
    }

    private void DrawBoxColliderGizmo(VDK_Collider collider, Color color)
    {
        Handles.color = color;
        Vector3 size = new Vector3(collider.boxCollider.sizeX, collider.boxCollider.sizeY, collider.boxCollider.sizeZ);
        
        // Draw wireframe box
        Handles.DrawWireCube(collider.transform.position, size);
        
        // Draw solid box (semi-transparent)
        Color solidColor = color;
        solidColor.a = 0.1f;
        Handles.color = solidColor;
        Handles.DrawWireCube(collider.transform.position, size);
    }

    private void DrawSphereColliderGizmo(VDK_Collider collider, Color color)
    {
        Handles.color = color;
        
        // Draw wireframe sphere
        Handles.DrawWireDisc(collider.transform.position, Vector3.up, collider.sphereColliderRadius);
        Handles.DrawWireDisc(collider.transform.position, Vector3.forward, collider.sphereColliderRadius);
        Handles.DrawWireDisc(collider.transform.position, Vector3.right, collider.sphereColliderRadius);
        
        // Draw solid sphere (semi-transparent)
        Color solidColor = color;
        solidColor.a = 0.1f;
        Handles.color = solidColor;
        Handles.SphereHandleCap(0, collider.transform.position, Quaternion.identity, collider.sphereColliderRadius * 2, EventType.Repaint);
    }

    private void DrawCapsuleColliderGizmo(VDK_Collider collider, Color color)
    {
        Handles.color = color;
        Vector3 position = collider.transform.position;
        float radius = collider.capsuleCollider.radius;
        float halfHeight = collider.capsuleCollider.halfHeight;

        // Calculate top and bottom points
        Vector3 top = position + Vector3.up * halfHeight;
        Vector3 bottom = position - Vector3.up * halfHeight;

        // Draw side lines
        Handles.DrawLine(top + Vector3.right * radius, bottom + Vector3.right * radius);
        Handles.DrawLine(top - Vector3.right * radius, bottom - Vector3.right * radius);
        Handles.DrawLine(top + Vector3.forward * radius, bottom + Vector3.forward * radius);
        Handles.DrawLine(top - Vector3.forward * radius, bottom - Vector3.forward * radius);

        // Draw top and bottom hemispheres
        DrawWireHemisphere(top, Vector3.up, radius);
        DrawWireHemisphere(bottom, Vector3.down, radius);

        // Draw middle cylinder
        Handles.DrawWireDisc(position, Vector3.up, radius);
        Handles.DrawWireDisc(top, Vector3.up, radius);
        Handles.DrawWireDisc(bottom, Vector3.up, radius);
    }

    private void DrawWireHemisphere(Vector3 center, Vector3 normal, float radius)
    {
        Vector3 tangent = Vector3.Cross(normal, Vector3.right).normalized;
        if (tangent.magnitude == 0) tangent = Vector3.Cross(normal, Vector3.forward).normalized;
        
        Vector3 binormal = Vector3.Cross(normal, tangent);
        
        // Draw circles
        Handles.DrawWireDisc(center, normal, radius);
        for (int i = 1; i < 4; i++)
        {
            float angle = i * Mathf.PI / 8;
            float r = Mathf.Sin(angle) * radius;
            float y = Mathf.Cos(angle) * radius;
            Vector3 offset = normal * y;
            Handles.DrawWireDisc(center + offset, normal, r);
        }
    }

    [DrawGizmo(GizmoType.Selected | GizmoType.NonSelected)]
    static void DrawGizmos(VDK_Collider collider, GizmoType gizmoType)
    {
        if (collider == null) return;

        // Draw a small icon to represent the collider when not selected
        if ((gizmoType & GizmoType.NonSelected) != 0)
        {
            string iconName = collider.colliderType switch
            {
                VDK_Collider.ColliderType.Box => "BoxCollider Gizmo",
                VDK_Collider.ColliderType.Sphere => "SphereCollider Gizmo",
                VDK_Collider.ColliderType.Capsule => "CapsuleCollider Gizmo",
                _ => "Collider Gizmo"
            };
            
            Gizmos.DrawIcon(collider.transform.position, iconName, true);
        }
    }
}