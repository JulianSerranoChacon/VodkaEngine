#include "Katernion.h"
#include "Vektor.h"

namespace vdk_Utils
{
Katernion::Katernion(float e, Vektor3 vec): _e(e)
{
    _x = vec.getX();
    _y = vec.getY();
    _z = vec.getZ();
}

}


