using UnityEditor;
using UnityEngine;

[CustomEditor(typeof(VDK_Transform))]
public class VDK_TransformEditor : Editor
{
    private SerializedProperty vdkTypeProp;
    private SerializedProperty positionProp;
    private SerializedProperty rotationProp;
    private SerializedProperty scaleProp;
    
    private VDK_Transform vdkTransform;
    private Transform unityTransform;
    
    private void OnEnable()
    {
        // Get all serialized properties
        vdkTypeProp = serializedObject.FindProperty("vdk_type");
        positionProp = serializedObject.FindProperty("position");
        rotationProp = serializedObject.FindProperty("rotation");
        scaleProp = serializedObject.FindProperty("scale");
        
        vdkTransform = (VDK_Transform)target;
        unityTransform = vdkTransform.transform;
        
        // Initial sync with local transform
        SyncFromLocalTransform();
    }

    public override void OnInspectorGUI()
    {
        serializedObject.Update();
        
        // Draw ComponentBase properties first
        EditorGUILayout.Space();
        EditorGUILayout.LabelField("Component Base", EditorStyles.boldLabel);
        
        // Make sure we're properly updating vdk_type
        EditorGUI.BeginChangeCheck();
        EditorGUILayout.PropertyField(vdkTypeProp, new GUIContent("VDK Type"));
        if (EditorGUI.EndChangeCheck())
        {
            // This ensures the property gets saved
            serializedObject.ApplyModifiedProperties();
        }
        
        EditorGUI.BeginChangeCheck();
        
        // Display position as Vector3
        Vector3 localPosition = new Vector3(
            positionProp.GetArrayElementAtIndex(0).floatValue,
            positionProp.GetArrayElementAtIndex(1).floatValue,
            positionProp.GetArrayElementAtIndex(2).floatValue);
        
        localPosition = EditorGUILayout.Vector3Field("Local Position", localPosition);
        
        // Display rotation as Euler angles
        Quaternion localRotation = new Quaternion(
            rotationProp.GetArrayElementAtIndex(0).floatValue,
            rotationProp.GetArrayElementAtIndex(1).floatValue,
            rotationProp.GetArrayElementAtIndex(2).floatValue,
            rotationProp.GetArrayElementAtIndex(3).floatValue);
        
        Vector3 localEuler = EditorGUILayout.Vector3Field("Local Rotation", localRotation.eulerAngles);
        localRotation = Quaternion.Euler(localEuler);
        
        // Display scale as Vector3
        Vector3 localScale = new Vector3(
            scaleProp.GetArrayElementAtIndex(0).floatValue,
            scaleProp.GetArrayElementAtIndex(1).floatValue,
            scaleProp.GetArrayElementAtIndex(2).floatValue);
        
        localScale = EditorGUILayout.Vector3Field("Local Scale", localScale);
        
        if (EditorGUI.EndChangeCheck())
        {
            // Update the serialized properties
            positionProp.GetArrayElementAtIndex(0).floatValue = localPosition.x;
            positionProp.GetArrayElementAtIndex(1).floatValue = localPosition.y;
            positionProp.GetArrayElementAtIndex(2).floatValue = localPosition.z;
            
            rotationProp.GetArrayElementAtIndex(0).floatValue = localRotation.x;
            rotationProp.GetArrayElementAtIndex(1).floatValue = localRotation.y;
            rotationProp.GetArrayElementAtIndex(2).floatValue = localRotation.z;
            rotationProp.GetArrayElementAtIndex(3).floatValue = localRotation.w;
            
            scaleProp.GetArrayElementAtIndex(0).floatValue = localScale.x;
            scaleProp.GetArrayElementAtIndex(1).floatValue = localScale.y;
            scaleProp.GetArrayElementAtIndex(2).floatValue = localScale.z;
            
            serializedObject.ApplyModifiedProperties();
            
            // Update Unity's local transform
            if (unityTransform != null)
            {
                Undo.RecordObject(unityTransform, "Change VDK Transform");
                unityTransform.localPosition = localPosition;
                unityTransform.localRotation = localRotation;
                unityTransform.localScale = localScale;
            }
        }
        
        // Check for changes in Unity's local transform
        if (unityTransform != null && unityTransform.hasChanged)
        {
            SyncFromLocalTransform();
            unityTransform.hasChanged = false;
        }
    }
    
    private void SyncFromLocalTransform()
    {
        if (unityTransform == null) return;
        
        // Get local transform values
        Vector3 localPos = unityTransform.localPosition;
        Quaternion localRot = unityTransform.localRotation;
        Vector3 localScl = unityTransform.localScale;
        
        // Update serialized properties
        positionProp.GetArrayElementAtIndex(0).floatValue = localPos.x;
        positionProp.GetArrayElementAtIndex(1).floatValue = localPos.y;
        positionProp.GetArrayElementAtIndex(2).floatValue = localPos.z;
        
        rotationProp.GetArrayElementAtIndex(0).floatValue = localRot.x;
        rotationProp.GetArrayElementAtIndex(1).floatValue = localRot.y;
        rotationProp.GetArrayElementAtIndex(2).floatValue = localRot.z;
        rotationProp.GetArrayElementAtIndex(3).floatValue = localRot.w;
        
        scaleProp.GetArrayElementAtIndex(0).floatValue = localScl.x;
        scaleProp.GetArrayElementAtIndex(1).floatValue = localScl.y;
        scaleProp.GetArrayElementAtIndex(2).floatValue = localScl.z;
        
        serializedObject.ApplyModifiedProperties();
    }
}