using UnityEngine;

[ExecuteInEditMode] // Add this attribute to the entire class
public class VDKTransform : ComponentBase
{
    [Header("Transform de VDK, sincroniza con el transform de Unity")]
    [Space(20)]
    [Header("Referencia al VDKTransform del padre (si lo hay)")]
    public VDKTransform parent = null;
    public Vector3 position = new Vector3(0, 0, 0);
    public Quaternion rotation = new Quaternion(0, 0, 0, 1);
    public Vector3 scale = new Vector3(1, 1, 1);

    private Transform _unityTransform;

    private void Reset()
{
    // Set reference to Unity's Transform
    _unityTransform = transform;
    position = _unityTransform.position;
    rotation = _unityTransform.rotation;
    scale = _unityTransform.localScale;

    // Find parent VDKTransform, but exclude itself
    VDKTransform foundParent = transform.parent != null ? transform.parent.GetComponentInParent<VDKTransform>() : null;

    if (foundParent != null && foundParent != this)
    {
        parent = foundParent;
    }
    else
    {
        parent = null;
    }
}


    private void Update()
    {
        // This will now work in both Edit and Play modes
        if (!Application.isPlaying)
        {
            EditModeUpdate();
        }
    }

    private void EditModeUpdate()
    {
        // Handle Unity-to-custom transform sync
        if (_unityTransform.hasChanged)
        {
            position = _unityTransform.localPosition;
            rotation = _unityTransform.localRotation;
            scale = _unityTransform.localScale;
            _unityTransform.hasChanged = false;
        }

        // Handle custom-to-Unity transform sync
        _unityTransform.localPosition = position;
        _unityTransform.localRotation = rotation;
        _unityTransform.localScale = scale;
    }
}
