using UnityEditor;
using UnityEngine;

[CustomEditor(typeof(VDK_Collider))]
public class VDKColliderEditor : Editor
{
    SerializedProperty vdkTypeProp;

    private void OnEnable()
    {
        // Get references to the serialized properties from ComponentBase
        vdkTypeProp = serializedObject.FindProperty("vdk_type");
    }

    public override void OnInspectorGUI()
    {
        var collider = (VDK_Collider)target;

        // Draw ComponentBase properties first
        EditorGUILayout.Space();
        EditorGUILayout.LabelField("Component Base", EditorStyles.boldLabel);
        EditorGUILayout.PropertyField(vdkTypeProp, new GUIContent("VDK Type"));

        // Draw the isTrigger of the collider
        collider.isTrigger = EditorGUILayout.Toggle("IsTrigger", collider.isTrigger);


        // Draw the collider type enum
        collider.colliderType = (VDK_Collider.ColliderType)EditorGUILayout.EnumPopup("Collider Type", collider.colliderType);

        // Draw material parameters (common to all colliders)
        EditorGUILayout.Space();
        EditorGUILayout.LabelField("Material", EditorStyles.boldLabel);
        collider.material.staticFriction = EditorGUILayout.FloatField("Static Friction", collider.material.staticFriction);
        collider.material.dynamicFriction = EditorGUILayout.FloatField("Dynamic Friction", collider.material.dynamicFriction);
        collider.material.restitution = EditorGUILayout.FloatField("Restitution", collider.material.restitution);

        // Draw collider-specific parameters
        switch (collider.colliderType)
        {
            case VDK_Collider.ColliderType.Box:
                EditorGUILayout.Space();
                EditorGUILayout.LabelField("Box Collider", EditorStyles.boldLabel);
                collider.boxCollider.sizeX = EditorGUILayout.FloatField("Size X", collider.boxCollider.sizeX);
                collider.boxCollider.sizeY = EditorGUILayout.FloatField("Size Y", collider.boxCollider.sizeY);
                collider.boxCollider.sizeZ = EditorGUILayout.FloatField("Size Z", collider.boxCollider.sizeZ);
                break;

            case VDK_Collider.ColliderType.Sphere:
                EditorGUILayout.Space();
                EditorGUILayout.LabelField("Sphere Collider", EditorStyles.boldLabel);
                collider.sphereColliderRadius = EditorGUILayout.FloatField("Radius", collider.sphereColliderRadius);
                break;

            case VDK_Collider.ColliderType.Capsule:
                EditorGUILayout.Space();
                EditorGUILayout.LabelField("Capsule Collider", EditorStyles.boldLabel);
                collider.capsuleCollider.radius = EditorGUILayout.FloatField("Radius", collider.capsuleCollider.radius);
                collider.capsuleCollider.halfHeight = EditorGUILayout.FloatField("Half Height", collider.capsuleCollider.halfHeight);
                break;
        }

        EditorGUILayout.Space();
        //Draw the collision layer
        collider.collisionLayer = EditorGUILayout.IntField("CollisionLayer", collider.collisionLayer);

        // Save any changes
        if (GUI.changed)
        {
            EditorUtility.SetDirty(collider);
        }
    }

    private void OnSceneGUI()
    {
        VDK_Collider collider = target as VDK_Collider;

        // Set up colors
        Color colliderColor = Color.green;

        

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
        // Draw a small icon to represent the collider when not selected
        if ((gizmoType & GizmoType.NonSelected) != 0)
        {
            switch (collider.colliderType)
            {
                case VDK_Collider.ColliderType.Box:
                    Gizmos.DrawIcon(collider.transform.position, "BoxCollider Gizmo", true);
                    break;
                case VDK_Collider.ColliderType.Sphere:
                    Gizmos.DrawIcon(collider.transform.position, "SphereCollider Gizmo", true);
                    break;
                case VDK_Collider.ColliderType.Capsule:
                    Gizmos.DrawIcon(collider.transform.position, "CapsuleCollider Gizmo", true);
                    break;
            }
        }
    }
}