#include "Serializable.h"

#include "Scene.h"


namespace vdk_EC {


VDK_Object* Serializable::getVDK_Object(std::unordered_map<std::string, SerializedObject> map, std::string variableName,const Scene* scene) const 
{
	uid_t uid = getValue<int>(map,variableName);

	VDK_Object* obj = scene->getVDK_Object(uid);

	return obj;
}

VDK_API const VDK_Object* Serializable::getVDK_Object(std::unordered_map<std::string, SerializedObject> map, std::string variableName) const
{

	uid_t uid = getValue<int>(map, variableName);

	VDK_Object* obj = Scene::_prefabsScene->getVDK_Object(uid);

	return obj;
}

}