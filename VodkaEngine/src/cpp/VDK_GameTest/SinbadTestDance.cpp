#include "SinbadTestDance.h"
#include "VDK_BasicComponents/RenderObject.h"

void SinbadTestDance::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map)
{

}


void SinbadTestDance::onEnable()
{
	_renderObject = getGameObject()->getComponent<vdk_basic_components::RenderObject>();

	_renderObject->PlayAnimation("Dance", true);
}
