using UnityEditor;
using UnityEngine;

[InitializeOnLoad]
public static class VDKAutoAdd
{
    static VDKAutoAdd()
    {
        // Existing hierarchy callbacks
        EditorApplication.hierarchyWindowItemOnGUI += OnHierarchyWindowItemOnGUI;
        EditorApplication.hierarchyChanged += OnHierarchyChanged;
        
        // New callback for component addition
        ObjectFactory.componentWasAdded += HandleComponentAdded;
    }

    private static void OnHierarchyWindowItemOnGUI(int instanceID, Rect selectionRect)
    {
        // Empty - we just need the callback to be registered
    }

    private static void OnHierarchyChanged()
    {
        // Only run when not in play mode
        if (Application.isPlaying) return;

        // Get all newly created GameObjects
        GameObject[] allObjects = Object.FindObjectsOfType<GameObject>();
        foreach (GameObject go in allObjects)
        {
            // Skip if it already has a GameObjectInfo component
            if (go.GetComponent<GameObjectInfo>() != null) continue;
            // Skip if it already has a VDK_Transform
            if (go.GetComponent<VDK_Transform>() != null) continue;
            
            // Skip prefabs and special objects
            if (PrefabUtility.IsPartOfPrefabAsset(go)) continue;
            if (go.hideFlags != HideFlags.None) continue;
            
            // Add GameObjectInfo component
            go.AddComponent<GameObjectInfo>();
            // Add VDK_Transform component
            go.AddComponent<VDK_Transform>();
        }
    }

    private static void HandleComponentAdded(Component component)
    {
        // Check if the added component is a VDK_Collider
        if (component is VDK_Collider)
        {
            GameObject go = component.gameObject;
            
            // Check if VDK_Rigidbody already exists
            if (!go.GetComponent<VDK_Rigidbody>())
            {
                Undo.AddComponent<VDK_Rigidbody>(go);
                Debug.Log($"Automatically added VDK_Rigidbody to {go.name} because it has a VDK_Collider");
            }
        }
    }
}