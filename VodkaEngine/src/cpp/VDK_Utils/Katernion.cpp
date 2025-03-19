#include "Katernion.h"
#include "Vektor.h"
#include <OgreQuaternion.h>
//#include <foundation/PxQuat.h>
#include <PxPhysicsAPI.h>

namespace vdk_Utils
{
Katernion::Katernion(float e, Vektor3 vec): _e(e)
{
    _x = vec.getX();
    _y = vec.getY();
    _z = vec.getZ();
}

Katernion::Katernion(Ogre::Quaternion q)
{
    _e = q.w;
    _x = q.x;
    _y = q.y;
    _z = q.z;
}

Katernion::Katernion(physx::PxQuat q)
{
    _e = q.w;
    _x = q.x;
    _y = q.y;
    _z = q.z;
}

Ogre::Quaternion Katernion::toOgreQuat()
{
    return Ogre::Quaternion(_e, _x, _y, _z);
}

physx::PxQuat Katernion::toPhysixQuat()
{
    return physx::PxQuat(_x, _y, _z, _e);
}

}


