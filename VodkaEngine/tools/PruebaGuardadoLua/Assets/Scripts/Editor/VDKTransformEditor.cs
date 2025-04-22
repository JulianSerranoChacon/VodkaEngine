using UnityEditor;
using UnityEngine;

[CustomEditor(typeof(VDK_Transform))]
public class VDK_TransformEditor : Editor
{
    private SerializedProperty namespaceProp;
    private SerializedProperty positionProp;
    private SerializedProperty rotationProp; // Quaternion (w, x, y, z)
    private SerializedProperty scaleProp;
    private SerializedProperty childrenProp;
    
    private VDK_Transform vdkTransform;
    private Transform unityTransform;
    
    private void OnEnable()
    {
        namespaceProp = serializedObject.FindProperty("_compNamespace");
        positionProp = serializedObject.FindProperty("position");
        rotationProp = serializedObject.FindProperty("rotation");
        scaleProp = serializedObject.FindProperty("scale");
        childrenProp= serializedObject.FindProperty("children");
        
        vdkTransform = (VDK_Transform)target;
        unityTransform = vdkTransform.transform;
        
        SyncFromLocalTransform();
    }

    public override void OnInspectorGUI()
    {
        serializedObject.Update();
        
        EditorGUILayout.Space();
        EditorGUILayout.LabelField("Component Base", EditorStyles.boldLabel);
        
        EditorGUI.BeginChangeCheck();
        EditorGUILayout.PropertyField(namespaceProp, new GUIContent("Namespace"));
        if (EditorGUI.EndChangeCheck())
        {
            serializedObject.ApplyModifiedProperties();
        }
        
        EditorGUI.BeginChangeCheck();
        
        // Position (Vector3) - Convert from Unity's left-handed to right-handed (flip Z)
        Vector3 localPosition = new Vector3(
            positionProp.GetArrayElementAtIndex(0).floatValue,
            positionProp.GetArrayElementAtIndex(1).floatValue,
            -positionProp.GetArrayElementAtIndex(2).floatValue); // Flip Z for display
        
        localPosition = EditorGUILayout.Vector3Field("Local Position (Right-handed)", localPosition);
        
        // Rotation (Quaternion - display all 4 components)
        EditorGUILayout.LabelField("Local Rotation (Right-handed Quaternion)");
        EditorGUI.indentLevel++;
        
        // Convert quaternion from left-handed to right-handed (negate x and y)
        Quaternion localRotation = new Quaternion(
            -rotationProp.GetArrayElementAtIndex(1).floatValue, // -x
            -rotationProp.GetArrayElementAtIndex(2).floatValue, // -y
            rotationProp.GetArrayElementAtIndex(3).floatValue,  // z
            rotationProp.GetArrayElementAtIndex(0).floatValue   // w
        );
        
        float w = EditorGUILayout.FloatField("W", localRotation.w);
        float x = EditorGUILayout.FloatField("X", localRotation.x);
        float y = EditorGUILayout.FloatField("Y", localRotation.y);
        float z = EditorGUILayout.FloatField("Z", localRotation.z);
        
        Quaternion newRotation = new Quaternion(x, y, z, w).normalized;
        EditorGUI.indentLevel--;
        
        // Scale (Vector3) - No conversion needed as scale is uniform
        Vector3 localScale = new Vector3(
            scaleProp.GetArrayElementAtIndex(0).floatValue,
            scaleProp.GetArrayElementAtIndex(1).floatValue,
            scaleProp.GetArrayElementAtIndex(2).floatValue);
        localScale = EditorGUILayout.Vector3Field("Local Scale", localScale);

        if (EditorGUI.EndChangeCheck())
        {
            // Update position - convert back to left-handed (flip Z)
            positionProp.GetArrayElementAtIndex(0).floatValue = localPosition.x;
            positionProp.GetArrayElementAtIndex(1).floatValue = localPosition.y;
            positionProp.GetArrayElementAtIndex(2).floatValue = -localPosition.z; // Flip Z back
            
            // Update rotation - convert back to left-handed (negate x and y)
            rotationProp.GetArrayElementAtIndex(0).floatValue = newRotation.w;
            rotationProp.GetArrayElementAtIndex(1).floatValue = -newRotation.x; // -x
            rotationProp.GetArrayElementAtIndex(2).floatValue = -newRotation.y; // -y
            rotationProp.GetArrayElementAtIndex(3).floatValue = newRotation.z;
            
            // Update scale
            scaleProp.GetArrayElementAtIndex(0).floatValue = localScale.x;
            scaleProp.GetArrayElementAtIndex(1).floatValue = localScale.y;
            scaleProp.GetArrayElementAtIndex(2).floatValue = localScale.z;
            
            serializedObject.ApplyModifiedProperties();
            
            // Update Unity transform - use converted values
            if (unityTransform != null)
            {
                Undo.RecordObject(unityTransform, "Change VDK Transform");
                unityTransform.localPosition = new Vector3(localPosition.x, localPosition.y, -localPosition.z);
                unityTransform.localRotation = new Quaternion(-newRotation.x, -newRotation.y, newRotation.z, newRotation.w);
                unityTransform.localScale = localScale;
            }
        }
        
        // Sync from Unity transform if changed
        if (unityTransform != null && unityTransform.hasChanged)
        {
            SyncFromLocalTransform();
            unityTransform.hasChanged = false;
        }
    }
    
    private void SyncFromLocalTransform()
    {
        if (unityTransform == null) return;
        
        // Get Unity's left-handed values
        Vector3 localPos = unityTransform.localPosition;
        Quaternion localRot = unityTransform.localRotation;
        Vector3 localScl = unityTransform.localScale;
        
        // Convert to right-handed for storage
        positionProp.GetArrayElementAtIndex(0).floatValue = localPos.x;
        positionProp.GetArrayElementAtIndex(1).floatValue = localPos.y;
        positionProp.GetArrayElementAtIndex(2).floatValue = -localPos.z; // Flip Z
        
        // Convert quaternion (negate x and y)
        rotationProp.GetArrayElementAtIndex(0).floatValue = localRot.w;
        rotationProp.GetArrayElementAtIndex(1).floatValue = -localRot.x; // -x
        rotationProp.GetArrayElementAtIndex(2).floatValue = -localRot.y; // -y
        rotationProp.GetArrayElementAtIndex(3).floatValue = localRot.z;
        
        // Scale remains the same
        scaleProp.GetArrayElementAtIndex(0).floatValue = localScl.x;
        scaleProp.GetArrayElementAtIndex(1).floatValue = localScl.y;
        scaleProp.GetArrayElementAtIndex(2).floatValue = localScl.z;
        
        serializedObject.ApplyModifiedProperties();
    }
}