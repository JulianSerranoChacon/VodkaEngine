using System;
using UnityEngine;


public class VDK_RigidBody : ComponentBase
{
    [Serializable]
    public enum RigidbodyType
    {
        Dynamic,
        Static
    }

    [Tooltip("Tipo de Rigidbody")]
    [Header("Tipo de Rigidbody")]
    public RigidbodyType rigidbodyType = RigidbodyType.Dynamic;

    [Header("Masa del Rigidbody")]
    public float mass = 1;

    [Header("Damping")]
    public bool useDamping = true;
    public float damping = 0.5f;

    public override void initData(int id)
    {
        _compNamespace = "vdk_physics";

        base.initData(id);

    }

}
