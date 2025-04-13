using UnityEditor;
using UnityEngine;
using System.IO;
using System;
using System.Diagnostics;
using System.Collections.Generic;
using System.Xml;

[CustomEditor(typeof(VDK_RenderObject))]
public class VDKMeshEditor : Editor
{
    public override void OnInspectorGUI()
    {
        VDK_RenderObject meshComponent = (VDK_RenderObject)target;

        // Mesh path field
        GUILayout.Label("Archivo de malla (.mesh)", EditorStyles.boldLabel);
        meshComponent.mesh = EditorGUILayout.TextField(meshComponent.mesh);
        if (GUILayout.Button("Buscar Mesh"))
        {
            string path = EditorUtility.OpenFilePanel("Selecciona una malla...", Application.dataPath, "mesh");
            if (!string.IsNullOrEmpty(path))
            {
                meshComponent.mesh = path.StartsWith(Application.dataPath) ? 
                    "Assets" + path.Substring(Application.dataPath.Length) : 
                    path;
                OgreMesh2UnityMesh.LoadOgreMesh(meshComponent, path);
            }
        }

        // Material path field
        GUILayout.Label("Archivo de material (.material)", EditorStyles.boldLabel);
        meshComponent.material = EditorGUILayout.TextField(meshComponent.material);
        if (GUILayout.Button("Buscar Material"))
        {
            string path = EditorUtility.OpenFilePanel("Selecciona un material...", Application.dataPath, "material");
            if (!string.IsNullOrEmpty(path))
            {
                meshComponent.material = path.StartsWith(Application.dataPath) ? 
                    "Assets" + path.Substring(Application.dataPath.Length) : 
                    path;
                LoadMaterial(meshComponent);
            }
        }

        if (GUI.changed)
        {
            EditorUtility.SetDirty(meshComponent);
        }
    }

    

    private void LoadMaterial(VDK_RenderObject meshComponent)
    {
        if (string.IsNullOrEmpty(meshComponent.material)) 
        {
            UnityEngine.Debug.LogError("Material path is empty");
            return;
        }

        MeshRenderer meshRenderer = meshComponent.GetComponent<MeshRenderer>();
        if (meshRenderer == null) 
            meshRenderer = meshComponent.gameObject.AddComponent<MeshRenderer>();

        Material mat = AssetDatabase.LoadAssetAtPath<Material>(meshComponent.material);
        if (mat != null)
        {
            meshRenderer.sharedMaterial = mat;
        }
        else
        {
            UnityEngine.Debug.LogError($"Failed to load material at path: {meshComponent.material}");
        }
    }

    [DrawGizmo(GizmoType.Selected | GizmoType.NonSelected)]
    static void DrawGizmos(VDK_RenderObject meshComponent, GizmoType gizmoType)
    {
        MeshFilter meshFilter = meshComponent.GetComponent<MeshFilter>();
        if (meshFilter != null && meshFilter.sharedMesh != null)
        {

            Gizmos.color = new Color(0.5f, 0.5f, 0.5f, 0.5f);
            // Draw the mesh as a wireframe
            Gizmos.DrawWireMesh(
                meshFilter.sharedMesh,
                meshComponent.transform.position,
                meshComponent.transform.rotation,
                meshComponent.transform.lossyScale
            );
        }
    }
}