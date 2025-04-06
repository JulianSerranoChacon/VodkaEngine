using UnityEditor;
using UnityEngine;
using System.IO;
using System;
using System.Diagnostics;
using System.Collections.Generic;
using System.Xml;

[CustomEditor(typeof(VDKMesh))]
public class VDKMeshEditor : Editor
{
    private string GetOgreConverterPath()
    {
        // Look for OgreXMLConverter.exe in this directory in a subfolder named "OgreXMLConverter"
        string ogreConverterPath = Path.Combine(Application.dataPath, "Editor/OgreXMLConverter", "OgreXMLConverter.exe");
        
        if (File.Exists(ogreConverterPath))
        {
            return ogreConverterPath;
        }
        else
        {
            UnityEngine.Debug.LogError("OgreXMLConverter.exe not found in the expected path: " + ogreConverterPath);
            return null;
        }

    }

    public override void OnInspectorGUI()
    {
        VDKMesh meshComponent = (VDKMesh)target;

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
                //LoadOgreMesh(meshComponent, path);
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
                //LoadMaterial(meshComponent);
            }
        }

        if (GUI.changed)
        {
            EditorUtility.SetDirty(meshComponent);
        }
    }

    // private void LoadOgreMesh(VDKMesh meshComponent, string meshPath)
    // {
    //     if (string.IsNullOrEmpty(meshPath)) return;

    //     string converterPath = GetOgreConverterPath();
    //     if (converterPath == null) return;

    //     // Convert .mesh to .mesh.xml
    //     string xmlPath = ConvertMeshToXml(meshPath, converterPath);
    //     if (string.IsNullOrEmpty(xmlPath)) return;

    //     // Parse the XML file
    //     Mesh unityMesh = ParseMeshXml(xmlPath);
    //     if (unityMesh != null)
    //     {
    //         // Save as asset if it's in Assets folder
    //         if (meshComponent.mesh.StartsWith("Assets"))
    //         {
    //             string assetPath = Path.ChangeExtension(meshComponent.mesh, ".asset");
    //             AssetDatabase.CreateAsset(unityMesh, assetPath);
    //             AssetDatabase.SaveAssets();
    //         }

    //         // Assign to mesh filter
    //         MeshFilter meshFilter = meshComponent.GetComponent<MeshFilter>();
    //         if (meshFilter == null) meshFilter = meshComponent.gameObject.AddComponent<MeshFilter>();
    //         meshFilter.sharedMesh = unityMesh;
    //     }

    //     // Clean up temporary XML file
    //     try { File.Delete(xmlPath); } catch { }
    // }

    // private string ConvertMeshToXml(string meshPath, string converterPath)
    // {
    //     string xmlPath = Path.ChangeExtension(meshPath, ".mesh.xml");

    //     ProcessStartInfo startInfo = new ProcessStartInfo
    //     {
    //         FileName = converterPath,
    //         Arguments = $"\"{meshPath}\"",
    //         UseShellExecute = false,
    //         RedirectStandardOutput = true,
    //         CreateNoWindow = false,
    //         WorkingDirectory = Path.GetDirectoryName(converterPath)
    //     };

    //     try
    //     {
    //         using (Process process = Process.Start(startInfo))
    //         {
    //             process.WaitForExit();
                
    //             if (process.ExitCode == 0 && File.Exists(xmlPath))
    //             {
    //                 UnityEngine.Debug.Log("Successfully converted to: " + xmlPath);
    //                 return xmlPath;
    //             }
    //             else
    //             {
    //                 UnityEngine.Debug.LogError($"Conversion failed with exit code {process.ExitCode}");
    //                 return null;
    //             }
    //         }
    //     }
    //     catch (Exception e)
    //     {
    //         UnityEngine.Debug.LogError("Conversion error: " + e.Message);
    //         return null;
    //     }
    // }

    // private Mesh ParseMeshXml(string xmlPath)
    // {
    //     if (!File.Exists(xmlPath))
    //     {
    //         UnityEngine.Debug.LogError("XML file not found: " + xmlPath);
    //         return null;
    //     }

    //     XmlDocument xmlDoc = new XmlDocument();
    //     xmlDoc.Load(xmlPath);

    //     Mesh mesh = new Mesh();
    //     mesh.name = Path.GetFileNameWithoutExtension(xmlPath);

    //     // Parse shared geometry
    //     XmlNode sharedGeometryNode = xmlDoc.SelectSingleNode("mesh/sharedgeometry");
    //     if (sharedGeometryNode != null)
    //     {
    //         ParseGeometry(sharedGeometryNode, mesh);
    //     }

    //     // Parse submeshes
    //     XmlNodeList submeshNodes = xmlDoc.SelectNodes("mesh/submeshes/submesh");
    //     if (submeshNodes != null && submeshNodes.Count > 0)
    //     {
    //         if (submeshNodes.Count == 1)
    //         {
    //             ParseSubmesh(submeshNodes[0], mesh);
    //         }
    //         else
    //         {
    //             // For multiple submeshes, combine them
    //             CombineInstance[] combine = new CombineInstance[submeshNodes.Count];
    //             for (int i = 0; i < submeshNodes.Count; i++)
    //             {
    //                 Mesh subMesh = new Mesh();
    //                 ParseGeometry(sharedGeometryNode, subMesh);
    //                 ParseSubmesh(submeshNodes[i], subMesh);
    //                 combine[i].mesh = subMesh;
    //                 combine[i].transform = Matrix4x4.identity;
    //             }
    //             mesh.CombineMeshes(combine, true, true);
    //         }
    //     }

    //     // Recalculate normals if needed
    //     if (mesh.normals == null || mesh.normals.Length == 0)
    //     {
    //         mesh.RecalculateNormals();
    //     }

    //     mesh.RecalculateBounds();
    //     mesh.Optimize();

    //     return mesh;
    // }

    // private void ParseGeometry(XmlNode geometryNode, Mesh mesh)
    // {
    //     int vertexCount = int.Parse(geometryNode.Attributes["vertexcount"].Value);
    //     List<Vector3> vertices = new List<Vector3>(vertexCount);
    //     List<Vector3> normals = new List<Vector3>(vertexCount);
    //     List<Vector2> uv = new List<Vector2>(vertexCount);

    //     XmlNodeList vertexNodes = geometryNode.SelectNodes("vertex");
    //     foreach (XmlNode vertexNode in vertexNodes)
    //     {
    //         // Position
    //         XmlNode positionNode = vertexNode.SelectSingleNode("position");
    //         float x = float.Parse(positionNode.Attributes["x"].Value);
    //         float y = float.Parse(positionNode.Attributes["y"].Value);
    //         float z = float.Parse(positionNode.Attributes["z"].Value);
    //         vertices.Add(new Vector3(x, y, z));

    //         // Normal
    //         XmlNode normalNode = vertexNode.SelectSingleNode("normal");
    //         if (normalNode != null)
    //         {
    //             x = float.Parse(normalNode.Attributes["x"].Value);
    //             y = float.Parse(normalNode.Attributes["y"].Value);
    //             z = float.Parse(normalNode.Attributes["z"].Value);
    //             normals.Add(new Vector3(x, y, z));
    //         }

    //         // Texture coordinates
    //         XmlNode texCoordNode = vertexNode.SelectSingleNode("texcoord");
    //         if (texCoordNode != null)
    //         {
    //             float u = float.Parse(texCoordNode.Attributes["u"].Value);
    //             float v = float.Parse(texCoordNode.Attributes["v"].Value);
    //             uv.Add(new Vector2(u, v));
    //         }
    //     }

    //     mesh.SetVertices(vertices);
    //     if (normals.Count == vertexCount) mesh.SetNormals(normals);
    //     if (uv.Count == vertexCount) mesh.SetUVs(0, uv);
    // }

    // private void ParseSubmesh(XmlNode submeshNode, Mesh mesh)
    // {
    //     XmlNode facesNode = submeshNode.SelectSingleNode("faces");
    //     int faceCount = int.Parse(facesNode.Attributes["count"].Value);
    //     List<int> triangles = new List<int>(faceCount * 3);

    //     XmlNodeList faceNodes = facesNode.SelectNodes("face");
    //     foreach (XmlNode faceNode in faceNodes)
    //     {
    //         int v1 = int.Parse(faceNode.Attributes["v1"].Value);
    //         int v2 = int.Parse(faceNode.Attributes["v2"].Value);
    //         int v3 = int.Parse(faceNode.Attributes["v3"].Value);
    //         triangles.Add(v1);
    //         triangles.Add(v2);
    //         triangles.Add(v3);
    //     }

    //     mesh.SetTriangles(triangles, 0);
    // }

    // private void LoadMaterial(VDKMesh meshComponent)
    // {
    //     if (string.IsNullOrEmpty(meshComponent.material)) return;

    //     MeshRenderer meshRenderer = meshComponent.GetComponent<MeshRenderer>();
    //     if (meshRenderer == null) meshRenderer = meshComponent.gameObject.AddComponent<MeshRenderer>();

    //     Material mat = AssetDatabase.LoadAssetAtPath<Material>(meshComponent.material);
    //     if (mat != null)
    //     {
    //         meshRenderer.sharedMaterial = mat;
    //     }
    // }

    [DrawGizmo(GizmoType.Selected | GizmoType.NonSelected)]
    static void DrawGizmos(VDKMesh meshComponent, GizmoType gizmoType)
    {
        MeshFilter meshFilter = meshComponent.GetComponent<MeshFilter>();
        if (meshFilter != null && meshFilter.sharedMesh != null)
        {
            Gizmos.color = Color.cyan;
            Gizmos.DrawWireMesh(
                meshFilter.sharedMesh,
                meshComponent.transform.position,
                meshComponent.transform.rotation,
                meshComponent.transform.lossyScale
            );
        }
    }
}