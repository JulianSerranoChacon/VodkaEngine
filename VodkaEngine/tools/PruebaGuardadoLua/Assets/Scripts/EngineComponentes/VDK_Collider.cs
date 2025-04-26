using System;
using UnityEngine;


public class VDK_Collider : ComponentBase
{
    [Serializable]
    public enum ColliderType
    {
        Box,
        Sphere,
        Capsule
    }

    [Serializable]
    public struct MaterialParameters
    {
        public float staticFriction;
        public float dynamicFriction;
        public float restitution;
    }

    [Serializable]
    public struct BoxColliderParameters
    {
        public float sizeX;
        public float sizeY;
        public float sizeZ;
    }

    [Serializable]
    public struct CapsuleColliderParameters
    {
        public float radius;
        public float halfHeight;
    }

    [Tooltip("El collider se comportara como un trigger")]
    public bool isTrigger = false;

    [Header("Tipo de collider")]
    [Tooltip("Tipo de collider: Box, Sphere, Capsule")]
    public ColliderType colliderType = ColliderType.Box;
    
    [Header("Material del collider")]
    [Tooltip("Material del collider: Fricción estática, fricción dinámica y restitución")]
    public MaterialParameters material = new MaterialParameters { staticFriction = 0.5f, dynamicFriction = 0.5f, restitution = 0.5f };
     
    [Header("Box Collider")]
    [Tooltip("Tamaño del Box Collider")]
    public BoxColliderParameters boxCollider = new BoxColliderParameters { sizeX = 1, sizeY = 1, sizeZ = 1 };
    [Header("Sphere Collider")]
    [Tooltip("Radio del Sphere Collider")]
    public float sphereColliderRadius = 1;
    
    [Header("Capsule Collider")]
    [Tooltip("Radio y altura del Capsule Collider")]
    public CapsuleColliderParameters capsuleCollider = new CapsuleColliderParameters { radius = 1, halfHeight = 1 };

    public int collisionLayer;

    public override void initData(int id)
    {
        _compNamespace = "vdk_physics";

        base.initData(id);
  
    }
}
