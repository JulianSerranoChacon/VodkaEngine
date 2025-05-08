using UnityEditor;
using UnityEngine;

[CustomEditor(typeof(VDK_Transform))]
public class VDK_TransformEditor : Editor
{
    private SerializedProperty namespaceProp;
    private SerializedProperty positionProp;
    private SerializedProperty rotationProp;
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
        childrenProp = serializedObject.FindProperty("children");
        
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
        
        // Position handling - stored as RH (Ogre), display as LH (Unity)
        Vector3 storedPosition = new Vector3(
            positionProp.GetArrayElementAtIndex(0).floatValue,
            positionProp.GetArrayElementAtIndex(1).floatValue,
            positionProp.GetArrayElementAtIndex(2).floatValue);
        
        // Convert to LH display for Unity: (x, y, z) → (-x, y, z)
        Vector3 displayedPosition = new Vector3(
            -storedPosition.x,  // Flip X
            storedPosition.y,
            storedPosition.z);
        
        displayedPosition = EditorGUILayout.Vector3Field("Local Position (Unity)", displayedPosition);
        
        // Rotation handling - convert stored RH to displayed LH
        EditorGUILayout.LabelField("Local Rotation (Unity Quaternion)");
        EditorGUI.indentLevel++;
        
        Quaternion storedRotation = new Quaternion(
            rotationProp.GetArrayElementAtIndex(1).floatValue, // x
            rotationProp.GetArrayElementAtIndex(2).floatValue, // y
            rotationProp.GetArrayElementAtIndex(3).floatValue, // z
            rotationProp.GetArrayElementAtIndex(0).floatValue  // w
        );
        
        // Convert to LH display: (x, y, z, w) → (-x, y, z, w)
        Quaternion displayedRotation = new Quaternion(
            storedRotation.x, // Flip X
            -storedRotation.y,
            -storedRotation.z,
            storedRotation.w
        );
        
        float w = EditorGUILayout.FloatField("W", displayedRotation.w);
        float x = EditorGUILayout.FloatField("X", displayedRotation.x);
        float y = EditorGUILayout.FloatField("Y", displayedRotation.y);
        float z = EditorGUILayout.FloatField("Z", displayedRotation.z);
        
        Quaternion newDisplayedRotation = new Quaternion(x, y, z, w).normalized;
        EditorGUI.indentLevel--;
        
        // Scale handling (no conversion needed)
        Vector3 localScale = new Vector3(
            scaleProp.GetArrayElementAtIndex(0).floatValue,
            scaleProp.GetArrayElementAtIndex(1).floatValue,
            scaleProp.GetArrayElementAtIndex(2).floatValue);
        localScale = EditorGUILayout.Vector3Field("Local Scale", localScale);

        if (EditorGUI.EndChangeCheck())
        {
            // Update position - convert from displayed LH back to stored RH
            positionProp.GetArrayElementAtIndex(0).floatValue = -displayedPosition.x; // Flip X back
            positionProp.GetArrayElementAtIndex(1).floatValue = displayedPosition.y;
            positionProp.GetArrayElementAtIndex(2).floatValue = displayedPosition.z;
            
            // Update rotation - convert LH back to RH for storage
            Quaternion newStoredRotation = new Quaternion(
                newDisplayedRotation.x, // Flip X back
                -newDisplayedRotation.y,
                -newDisplayedRotation.z,
                newDisplayedRotation.w
            );
            
            rotationProp.GetArrayElementAtIndex(0).floatValue = newStoredRotation.w;
            rotationProp.GetArrayElementAtIndex(1).floatValue = newStoredRotation.x;
            rotationProp.GetArrayElementAtIndex(2).floatValue = newStoredRotation.y;
            rotationProp.GetArrayElementAtIndex(3).floatValue = newStoredRotation.z;
            
            // Update scale
            scaleProp.GetArrayElementAtIndex(0).floatValue = localScale.x;
            scaleProp.GetArrayElementAtIndex(1).floatValue = localScale.y;
            scaleProp.GetArrayElementAtIndex(2).floatValue = localScale.z;
            
            serializedObject.ApplyModifiedProperties();
            
            // Update Unity transform
            if (unityTransform != null)
            {
                Undo.RecordObject(unityTransform, "Change VDK Transform");
                unityTransform.localPosition = displayedPosition;
                unityTransform.localRotation = newDisplayedRotation;
                unityTransform.localScale = localScale;
                EditorUtility.SetDirty(unityTransform);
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
        
        // Convert Unity's LH position to RH for storage
        positionProp.GetArrayElementAtIndex(0).floatValue = -unityTransform.localPosition.x; // Flip X
        positionProp.GetArrayElementAtIndex(1).floatValue = unityTransform.localPosition.y;
        positionProp.GetArrayElementAtIndex(2).floatValue = unityTransform.localPosition.z;
        
        // Convert Unity's LH rotation to RH for storage
        Quaternion unityRot = unityTransform.localRotation;
        Quaternion storedRotation = new Quaternion(
            unityRot.x, // Flip X
            -unityRot.y,
            -unityRot.z,
            unityRot.w
        );
        
        rotationProp.GetArrayElementAtIndex(0).floatValue = storedRotation.w;
        rotationProp.GetArrayElementAtIndex(1).floatValue = storedRotation.x;
        rotationProp.GetArrayElementAtIndex(2).floatValue = storedRotation.y;
        rotationProp.GetArrayElementAtIndex(3).floatValue = storedRotation.z;
        
        // Store scale
        scaleProp.GetArrayElementAtIndex(0).floatValue = unityTransform.localScale.x;
        scaleProp.GetArrayElementAtIndex(1).floatValue = unityTransform.localScale.y;
        scaleProp.GetArrayElementAtIndex(2).floatValue = unityTransform.localScale.z;
        
        serializedObject.ApplyModifiedProperties();
    }
}