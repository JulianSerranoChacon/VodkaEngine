#include "Katernion.h"
#include "Vektor.h"
#include <OgreQuaternion.h>
#include <PxPhysicsAPI.h>

namespace vdk_Utils
{
Katernion::Katernion(float e, Vektor3 vec): _e(e)
{
    _x = vec.getX();
    _y = vec.getY();
    _z = vec.getZ();
}

Katernion::Katernion(const Ogre::Quaternion &q)
{
    _e = q.w;
    _x = q.x;
    _y = q.y;
    _z = q.z;
}

Katernion::Katernion(const physx::PxQuat &q)
{
    _e = q.w;
    _x = q.x;
    _y = q.y;
    _z = q.z;
}

Katernion::Katernion(float roll, float pitch, float yaw)
{
    const double DEG_TO_RAD = M_PI / 180.0;
    roll *= DEG_TO_RAD;
    pitch *= DEG_TO_RAD;
    yaw *= DEG_TO_RAD; 


    double cr = cos(roll * 0.5);
    double sr = sin(roll * 0.5);
    double cp = cos(pitch * 0.5);
    double sp = sin(pitch * 0.5);
    double cy = cos(yaw * 0.5);
    double sy = sin(yaw * 0.5);

    _e = cr * cp * cy + sr * sp * sy;
    _x = sr * cp * cy - cr * sp * sy;
    _y = cr * sp * cy + sr * cp * sy;
    _z = cr * cp * sy - sr * sp * cy;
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


