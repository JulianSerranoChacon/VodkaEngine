using UnityEditor;
using UnityEngine;
using System.IO;

[CustomEditor(typeof(VDK_SoundEmitter))]
public class VDKSoundEmitterEditor : Editor
{
    private static readonly Color OrangeFill = new Color(1f, 0.6f, 0.2f, 0.3f);  // Transparent orange for fill
    private static readonly Color OrangeWire = new Color(1f, 0.5f, 0f, 0.8f);    // Solid orange for wires
    private static readonly Color OrangeIcon = new Color(1f, 0.6f, 0f, 1f);     // Bright orange for icon

    public override void OnInspectorGUI()
    {
        serializedObject.Update();

        VDK_SoundEmitter emitter = target as VDK_SoundEmitter;

        // Audio Clip field with browse button
        EditorGUILayout.BeginHorizontal();

        GUIStyle labelStyle = new GUIStyle(GUI.skin.label);
        labelStyle.normal.textColor = Color.white;
        labelStyle.fontStyle = FontStyle.Bold;

        EditorGUILayout.LabelField("Archivo de Audio", labelStyle, GUILayout.Width(EditorGUIUtility.labelWidth - 4));
        EditorGUILayout.SelectableLabel(emitter.audioClip, EditorStyles.textField, GUILayout.Height(EditorGUIUtility.singleLineHeight));
        
        if (GUILayout.Button("Buscar...", GUILayout.Width(80)))
        {
            string path = EditorUtility.OpenFilePanel("Selecciona archivo de audio...", Application.dataPath, "wav,mp3,ogg,aiff");
            if (!string.IsNullOrEmpty(path))
            {
                if (path.StartsWith(Application.dataPath))
                {
                    emitter.audioClip = "Assets" + path.Substring(Application.dataPath.Length);
                }
                else
                {
                    emitter.audioClip = path;
                }
                EditorUtility.SetDirty(emitter);
            }
        }
        EditorGUILayout.EndHorizontal();

        DrawPropertiesExcluding(serializedObject, "audioClip");
        serializedObject.ApplyModifiedProperties();
    }

    private void OnSceneGUI()
    {
        VDK_SoundEmitter emitter = target as VDK_SoundEmitter;
        if (emitter == null) return;

        DrawSoundRange(emitter);
        DrawSoundInfo(emitter);
    }

    private void DrawSoundRange(VDK_SoundEmitter emitter)
    {
        Handles.color = OrangeWire;
        Vector3 position = emitter.transform.position;

        // Draw min distance sphere
        Handles.DrawWireDisc(position, Vector3.up, emitter.minDistance);
        Handles.DrawWireDisc(position, Vector3.forward, emitter.minDistance);
        Handles.DrawWireDisc(position, Vector3.right, emitter.minDistance);

        // Draw max distance sphere
        Handles.DrawWireDisc(position, Vector3.up, emitter.maxDistance);
        Handles.DrawWireDisc(position, Vector3.forward, emitter.maxDistance);
        Handles.DrawWireDisc(position, Vector3.right, emitter.maxDistance);

    }

    private void DrawSoundInfo(VDK_SoundEmitter emitter)
    {
        Vector3 position = emitter.transform.position + Vector3.up * 0.5f;
        
        string info = $"Sound ID: {emitter.audioID}\n" +
                     $"Group: {emitter.soundGroup}\n" +
                     (string.IsNullOrEmpty(emitter.audioClip) ? "No clip" : Path.GetFileName(emitter.audioClip));

        GUIStyle style = new GUIStyle();
        style.normal.textColor = Color.white;
        style.fontSize = 10;
        style.alignment = TextAnchor.UpperLeft;
        style.padding = new RectOffset(5, 5, 5, 5);
        style.normal.background = MakeTex(2, 2, new Color(0.2f, 0.2f, 0.2f, 0.8f));

        Handles.Label(position, info, style);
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
    static void DrawGizmos(VDK_SoundEmitter emitter, GizmoType gizmoType)
    {
        Gizmos.color = OrangeIcon;
        Gizmos.DrawIcon(emitter.transform.position, "AudioSource Gizmo", true);

        // Always draw range for selected emitters
        if ((gizmoType & GizmoType.Selected) != 0)
        {
            Gizmos.color = OrangeWire;
            Gizmos.DrawWireSphere(emitter.transform.position, emitter.minDistance);
            Gizmos.DrawWireSphere(emitter.transform.position, emitter.maxDistance);
        }
    }
}