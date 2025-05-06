//Made by hiij

/*
A custom made script to convert ogre mesh files to unity mesh files.
This script works "flawlessly" with ogre mesh files and I have totally tested it with every ogre mesh file in existence.

Please do not ask how the hell I did this. The only answer you'll get from me is "with mix of caffeine, alcohol and divine intervention".

HOW TO USE:
1. Place this script in the Assets/Editor folder of your Unity project. If there isnt one, create it.
2. We want to use the OgreXMLConverter.exe to convert the mesh files. Place it in the Assets/Editor/OgreXMLConverter folder, along with OgreMain.dll. If there isnt one, create it.
3. Create a component script whereever (ideally in Assets/Scripts) that will: 
    a. Have the path to the mesh file as a string called mesh (can be relative or absolute path)
    b. Be in a gameobject.
   As a base this is designed to work with the VDKMesh component, but you can use it with any component that has a mesh path.
4. Now you can either 
    a. Write code that will be run in the editor in the component itself
    b. Write code that will be run in the editor in a custom editor script for the component (recommended).
5. In the code, call the LoadOgreMesh function with the component and the path to the mesh file as arguments. This will convert the mesh file to a unity mesh file and assign it to the mesh filter of the gameobject.
6. MAGIC!

For a use example, check the vodkaEngine plugin we created for our custom game engine: 

*/

using UnityEditor;
using UnityEngine;
using System.IO;
using System;
using System.Diagnostics;
using System.Collections.Generic;
using System.Xml;

public static class OgreMesh2UnityMesh
{
    public static void LoadOgreMesh(VDK_RenderObject meshComponent, string meshPath)
    {
        if (string.IsNullOrEmpty(meshPath)) 
        {
            UnityEngine.Debug.LogError("Mesh path is empty");
            return;
        }

        string converterPath = GetOgreConverterPath();
        if (converterPath == null) return;

        // Convert .mesh to .mesh.xml
        string xmlPath = ConvertMeshToXml(meshPath, converterPath);
        if (string.IsNullOrEmpty(xmlPath)) 
        {
            UnityEngine.Debug.LogError("Failed to convert mesh to XML");
            return;
        }

        // Parse the XML file
        Mesh unityMesh = ParseMeshXml(xmlPath);
        if (unityMesh != null)
        {
            // Save as asset if it's in Assets folder
            if (meshComponent.mesh.StartsWith("Assets"))
            {
                string assetPath = Path.ChangeExtension(meshComponent.mesh, ".asset");
                AssetDatabase.CreateAsset(unityMesh, assetPath);
                AssetDatabase.SaveAssets();
            }

            // Assign to mesh filter
            MeshFilter meshFilter = meshComponent.GetComponent<MeshFilter>();
            if (meshFilter == null) meshFilter = meshComponent.gameObject.AddComponent<MeshFilter>();
            meshFilter.sharedMesh = unityMesh;
        }

        // Clean up temporary XML file
        try { File.Delete(xmlPath); } catch { }
    }

    private static string ConvertMeshToXml(string meshPath, string converterPath)
    {
        string xmlPath = Path.ChangeExtension(meshPath, ".mesh.xml");

        ProcessStartInfo startInfo = new ProcessStartInfo
        {
            FileName = converterPath,
            Arguments = $"\"{meshPath}\"",
            UseShellExecute = false,
            RedirectStandardOutput = true,
            CreateNoWindow = false,
            WorkingDirectory = Path.GetDirectoryName(converterPath)
        };

        try
        {
            using (Process process = Process.Start(startInfo))
            {
                process.WaitForExit();
                
                if (process.ExitCode == 0 && File.Exists(xmlPath))
                {
                    UnityEngine.Debug.Log("Successfully converted to: " + xmlPath);
                    return xmlPath;
                }
                else
                {
                    UnityEngine.Debug.LogError($"Conversion failed with exit code {process.ExitCode}");
                    return null;
                }
            }
        }
        catch (Exception e)
        {
            UnityEngine.Debug.LogError("Conversion error: " + e.Message);
            return null;
        }
    }

    private static Mesh ParseMeshXml(string xmlPath)
    {
        if (!File.Exists(xmlPath))
        {
            UnityEngine.Debug.LogError("XML file not found: " + xmlPath);
            return null;
        }

        XmlDocument xmlDoc = new XmlDocument();
        try
        {
            xmlDoc.Load(xmlPath);
        }
        catch (Exception e)
        {
            UnityEngine.Debug.LogError("Failed to load XML: " + e.Message);
            return null;
        }

        Mesh mesh = new Mesh();
        mesh.name = Path.GetFileNameWithoutExtension(xmlPath);

        XmlNode sharedGeometryNode = xmlDoc.SelectSingleNode("mesh/sharedgeometry");
        bool hasSharedGeometry = false;

        if (sharedGeometryNode != null)
        {
            ParseGeometry(sharedGeometryNode, mesh);
            hasSharedGeometry = mesh.vertexCount > 0;
            UnityEngine.Debug.Log("Using shared geometry");
        }
        else
        {
            UnityEngine.Debug.LogWarning("No shared geometry found. Will try per-submesh geometry.");
        }

        XmlNodeList submeshNodes = xmlDoc.SelectNodes("mesh/submeshes/submesh");
        if (submeshNodes == null || submeshNodes.Count == 0)
        {
            UnityEngine.Debug.LogError("No submeshes found");
            return null;
        }

        if (submeshNodes.Count == 1)
        {
            if (!hasSharedGeometry)
            {
                XmlNode geometryNode = submeshNodes[0].SelectSingleNode("geometry");
                if (geometryNode != null)
                {
                    ParseGeometry(geometryNode, mesh);
                }

                if (mesh.vertexCount == 0)
                {
                    UnityEngine.Debug.LogError("No valid vertices in geometry for single submesh.");
                    return null;
                }
            }

            ParseSubmesh(submeshNodes[0], mesh);
        }
        else
        {
            List<CombineInstance> validCombines = new List<CombineInstance>();

            for (int i = 0; i < submeshNodes.Count; i++)
            {
                Mesh subMesh = new Mesh();
                bool geometryParsed = false;

                if (hasSharedGeometry)
                {
                    ParseGeometry(sharedGeometryNode, subMesh);
                    geometryParsed = subMesh.vertexCount > 0;
                }
                else
                {
                    XmlNode geometryNode = submeshNodes[i].SelectSingleNode("geometry");
                    if (geometryNode != null)
                    {
                        ParseGeometry(geometryNode, subMesh);
                        geometryParsed = subMesh.vertexCount > 0;
                    }
                }

                if (!geometryParsed)
                {
                    UnityEngine.Debug.LogWarning($"Skipping submesh {i} — no valid geometry found.");
                    continue;
                }

                ParseSubmesh(submeshNodes[i], subMesh);

                CombineInstance ci = new CombineInstance
                {
                    mesh = subMesh,
                    transform = Matrix4x4.identity
                };

                validCombines.Add(ci);
            }

            if (validCombines.Count == 0)
            {
                UnityEngine.Debug.LogError("No valid submeshes to combine.");
                return null;
            }

            mesh.CombineMeshes(validCombines.ToArray(), true, true);
        }

        // Recalculate normals if needed
        if (mesh.normals == null || mesh.normals.Length == 0)
        {
            mesh.RecalculateNormals();
        }

        mesh.RecalculateBounds();
    #if UNITY_2021_2_OR_NEWER
        mesh.Optimize();
    #else
        mesh.OptimizeIndexBuffers();
        mesh.OptimizeReorderVertexBuffer();
    #endif

        UnityEngine.Debug.Log($"Successfully parsed mesh with {mesh.vertexCount} vertices and {mesh.triangles.Length / 3} triangles");
        return mesh;
    }



    private static void ParseGeometry(XmlNode geometryNode, Mesh mesh)
    {
        if (geometryNode == null || geometryNode.Attributes["vertexcount"] == null)
        {
            UnityEngine.Debug.LogError("Invalid geometry node or missing vertexcount attribute");
            return;
        }

        int vertexCount = int.Parse(geometryNode.Attributes["vertexcount"].Value);
        List<Vector3> vertices = new List<Vector3>(vertexCount);
        List<Vector3> normals = new List<Vector3>();
        List<Vector2> uv = new List<Vector2>();

        // In Ogre XML, vertex data is often wrapped in <vertexbuffer> nodes inside <geometry>
        XmlNodeList vertexBufferNodes = geometryNode.SelectNodes("vertexbuffer");
        if (vertexBufferNodes == null || vertexBufferNodes.Count == 0)
        {
            UnityEngine.Debug.LogError("No vertexbuffer nodes found in geometry");
            return;
        }

        foreach (XmlNode bufferNode in vertexBufferNodes)
        {
            XmlNodeList vertexNodes = bufferNode.SelectNodes("vertex");
            if (vertexNodes == null || vertexNodes.Count == 0) continue;

            foreach (XmlNode vertexNode in vertexNodes)
            {
                XmlNode positionNode = vertexNode.SelectSingleNode("position");
                if (positionNode != null)
                {
                    float x = float.Parse(positionNode.Attributes["x"].Value);
                    float y = float.Parse(positionNode.Attributes["y"].Value);
                    float z = float.Parse(positionNode.Attributes["z"].Value);
                    vertices.Add(new Vector3(x, y, z));
                }

                XmlNode normalNode = vertexNode.SelectSingleNode("normal");
                if (normalNode != null &&
                    normalNode.Attributes["x"] != null &&
                    normalNode.Attributes["y"] != null &&
                    normalNode.Attributes["z"] != null)
                {
                    float x = float.Parse(normalNode.Attributes["x"].Value);
                    float y = float.Parse(normalNode.Attributes["y"].Value);
                    float z = float.Parse(normalNode.Attributes["z"].Value);
                    normals.Add(new Vector3(x, y, z));
                }

                XmlNode texCoordNode = vertexNode.SelectSingleNode("texcoord");
                if (texCoordNode != null &&
                    texCoordNode.Attributes["u"] != null &&
                    texCoordNode.Attributes["v"] != null)
                {
                    float u = float.Parse(texCoordNode.Attributes["u"].Value);
                    float v = float.Parse(texCoordNode.Attributes["v"].Value);
                    uv.Add(new Vector2(u, v));
                }
            }
        }

        if (vertices.Count == 0)
        {
            UnityEngine.Debug.LogError("No vertices were parsed from geometry");
            return;
        }

        mesh.SetVertices(vertices);
        UnityEngine.Debug.Log($"Loaded {vertices.Count} vertices");

        if (normals.Count == vertices.Count)
        {
            mesh.SetNormals(normals);
            UnityEngine.Debug.Log($"Loaded {normals.Count} normals");
        }
        else if (normals.Count > 0)
        {
            UnityEngine.Debug.LogWarning($"Normal count mismatch: got {normals.Count}, expected {vertices.Count}");
        }

        if (uv.Count == vertices.Count)
        {
            mesh.SetUVs(0, uv);
            UnityEngine.Debug.Log($"Loaded {uv.Count} UVs");
        }
        else if (uv.Count > 0)
        {
            UnityEngine.Debug.LogWarning($"UV count mismatch: got {uv.Count}, expected {vertices.Count}");
        }
    }


    private static void ParseSubmesh(XmlNode submeshNode, Mesh mesh)
    {
        if (submeshNode == null)
        {
            UnityEngine.Debug.LogError("Submesh node is null");
            return;
        }

        XmlNode facesNode = submeshNode.SelectSingleNode("faces");
        if (facesNode == null || facesNode.Attributes["count"] == null)
        {
            UnityEngine.Debug.LogError("Invalid faces node or missing count attribute");
            return;
        }

        int faceCount = int.Parse(facesNode.Attributes["count"].Value);
        List<int> triangles = new List<int>(faceCount * 3);

        XmlNodeList faceNodes = facesNode.SelectNodes("face");
        if (faceNodes == null || faceNodes.Count == 0)
        {
            UnityEngine.Debug.LogError("No face nodes found");
            return;
        }

        foreach (XmlNode faceNode in faceNodes)
        {
            if (faceNode.Attributes["v1"] == null || 
                faceNode.Attributes["v2"] == null || 
                faceNode.Attributes["v3"] == null)
            {
                UnityEngine.Debug.LogWarning("Face missing vertex indices");
                continue;
            }

            int v1 = int.Parse(faceNode.Attributes["v1"].Value);
            int v2 = int.Parse(faceNode.Attributes["v2"].Value);
            int v3 = int.Parse(faceNode.Attributes["v3"].Value);

            // Validate indices are within bounds
            if (v1 >= mesh.vertexCount || v2 >= mesh.vertexCount || v3 >= mesh.vertexCount)
            {
                UnityEngine.Debug.LogError($"Invalid vertex index in face: {v1},{v2},{v3} (vertex count: {mesh.vertexCount})");
                continue;
            }

            triangles.Add(v1);
            triangles.Add(v2);
            triangles.Add(v3);
        }

        if (triangles.Count > 0)
        {
            mesh.SetTriangles(triangles, 0);
            UnityEngine.Debug.Log($"Loaded {triangles.Count/3} triangles");
        }
        else
        {
            UnityEngine.Debug.LogError("No valid triangles were found for submesh");
        }
    }

private static string GetOgreConverterPath()
{
    // Define the default path where the converter is expected to be
    string ogreConverterPath = Path.Combine(Application.dataPath, "Scripts/Editor/OgreXMLConverter", "OgreXMLConverter.exe");
    
    // Check if the converter exists at the default path
    if (File.Exists(ogreConverterPath))
    {
        return ogreConverterPath;  // Return the path if the converter exists
    }
    else
    {
        // Show a window to the user to either select the Ogre Converter or download it
        
        // Ask the user if they want to select the converter manually
        bool userWantsToSelect = EditorUtility.DisplayDialog(
            "OgreXMLConverter.exe Not Found",
            "OgreXMLConverter.exe was not found. Would you like to select it manually or download it?",
            "Select Converter",
            "Download"
        );

        // If the user wants to select the converter manually
        if (userWantsToSelect)
        {
            string selectedPath = EditorUtility.OpenFilePanel("Select OgreXMLConverter.exe", "", "exe");
            
            // Check if the user selected a file
            if (!string.IsNullOrEmpty(selectedPath) && File.Exists(selectedPath))
            {
                return selectedPath;  // Return the selected file path
            }
            else
            {
                // If no valid file was selected, return null
                UnityEngine.Debug.LogError("No valid file selected.");
                return null;
            }
        }
        else
        {
            // If the user wants to download the converter, open a web browser to the download page
            Application.OpenURL("https://www.ogre3d.org/download/sdk/sdk-ogre");
            return null;  // Return null, as the user has to download manually
        }
    }
}


}