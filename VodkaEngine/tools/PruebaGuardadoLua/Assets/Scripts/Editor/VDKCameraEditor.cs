using UnityEditor;
using UnityEngine;

[CustomEditor(typeof(VDK_CameraComponent))]
public class VDKCameraEditor : Editor
{
    private void OnSceneGUI()
    {
        VDK_CameraComponent camera = target as VDK_CameraComponent;
        if (camera == null) return;

        DrawCameraFrustum(camera);
        DrawCameraInfo(camera);
    }

    private void DrawCameraFrustum(VDK_CameraComponent camera)
    {
        Transform transform = camera.transform;
        Vector3 position = transform.position;
        Quaternion rotation = transform.rotation;
        
        float fov = camera.fieldOfView;
        float aspect = camera.aspectRatio;
        float near = camera.nearClipDistance;
        float far = camera.farClipDistance;

        // Calculate frustum points
        Vector3[] nearCorners = new Vector3[4];
        Vector3[] farCorners = new Vector3[4];

        CalculateFrustumCorners(fov, aspect, -near, rotation, position, nearCorners);
        CalculateFrustumCorners(fov, aspect, -far, rotation, position, farCorners);

        // Draw frustum
        Handles.color = Color.cyan;
        
        // Near plane
        Handles.DrawLine(nearCorners[0], nearCorners[1]);
        Handles.DrawLine(nearCorners[1], nearCorners[3]);
        Handles.DrawLine(nearCorners[3], nearCorners[2]);
        Handles.DrawLine(nearCorners[2], nearCorners[0]);

        // Far plane
        Handles.DrawLine(farCorners[0], farCorners[1]);
        Handles.DrawLine(farCorners[1], farCorners[3]);
        Handles.DrawLine(farCorners[3], farCorners[2]);
        Handles.DrawLine(farCorners[2], farCorners[0]);

        // Connecting lines
        Handles.DrawLine(nearCorners[0], farCorners[0]);
        Handles.DrawLine(nearCorners[1], farCorners[1]);
        Handles.DrawLine(nearCorners[2], farCorners[2]);
        Handles.DrawLine(nearCorners[3], farCorners[3]);

        // Draw forward vector
        Handles.color = Color.blue;
        Handles.ArrowHandleCap(0, position, rotation, HandleUtility.GetHandleSize(position), EventType.Repaint);
    }

    private void CalculateFrustumCorners(float fov, float aspect, float distance, Quaternion rotation, Vector3 position, Vector3[] corners)
    {
        float halfFov = fov * 0.5f * Mathf.Deg2Rad;
        float halfHeight = distance * Mathf.Tan(halfFov);
        float halfWidth = halfHeight * aspect;

        // Local space corners
        Vector3 topLeft = new Vector3(-halfWidth, halfHeight, distance);
        Vector3 topRight = new Vector3(halfWidth, halfHeight, distance);
        Vector3 bottomLeft = new Vector3(-halfWidth, -halfHeight, distance);
        Vector3 bottomRight = new Vector3(halfWidth, -halfHeight, distance);

        // Transform to world space
        corners[0] = position + rotation * topLeft;
        corners[1] = position + rotation * topRight;
        corners[2] = position + rotation * bottomLeft;
        corners[3] = position + rotation * bottomRight;
    }

    private void DrawCameraInfo(VDK_CameraComponent camera)
    {
        Vector3 position = camera.transform.position;
        
        // Create label content
        string info = $"FOV: {camera.fieldOfView}°\n" +
                     $"Aspect: {camera.aspectRatio:F2}\n" +
                     $"Clipping: {camera.nearClipDistance:F2}-{camera.farClipDistance:F2}";

        // Style setup
        GUIStyle style = new GUIStyle();
        style.normal.textColor = Color.white;
        style.fontSize = 10;
        style.alignment = TextAnchor.UpperLeft;
        style.padding = new RectOffset(5, 5, 5, 5);
        style.normal.background = MakeTex(2, 2, new Color(0, 0, 0, 0.5f));

        // Draw label
        Handles.Label(position + camera.transform.up * 0.5f, info, style);
    }

    private Texture2D MakeTex(int width, int height, Color col)
    {
        Color[] pix = new Color[width * height];
        for (int i = 0; i < pix.Length; i++)
            pix[i] = col;
        Texture2D result = new Texture2D(width, height);
        result.SetPixels(pix);
        result.Apply();
        return result;
    }

    [DrawGizmo(GizmoType.Selected | GizmoType.NonSelected)]
    static void DrawGizmos(VDK_CameraComponent camera, GizmoType gizmoType)
    {
        if ((gizmoType & GizmoType.Selected) != 0)
        {
            // Selected cameras get the full frustum drawn by OnSceneGUI
        }
        else
        {
            // Non-selected cameras just get an icon
            Gizmos.DrawIcon(camera.transform.position, "Camera Gizmo", true);
        }
    }
}