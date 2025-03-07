#include "Transform.h"
#include "GameObject.h"

namespace vdk_EC
{

VDK_API void Transform::setActiveAllChildren(bool active)
{
    for (int i = 0; i < children.size(); i++)
    {
        if (children[i] != nullptr) //solo porsiaca
        {
            children[i]->setActiveInHierarchy(active);
        }
    }
}
} // namespace vdk_EC