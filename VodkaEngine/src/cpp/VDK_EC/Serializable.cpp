#include "Serializable.h"

#include "Scene.h"

using namespace vdk_Utils;


namespace vdk_EC {


VDK_Object* Serializable::getReference(std::unordered_map<std::string, SerializedObject> map, std::string variableName,const Scene* scene) const 
{
	uid_t uid = getValue<int>(map,variableName);

	VDK_Object* obj = scene->getVDK_Object(uid);

	return obj;
}

VDK_Object* Serializable::getPrefabReference(std::unordered_map<std::string, SerializedObject> map, std::string variableName) const
{

	uid_t uid = getValue<int>(map, variableName);

	VDK_Object* obj = Scene::_prefabsScene->getVDK_Object(uid);

	return obj;
}

vdk_Utils::Vektor3 Serializable::getVektor3(std::unordered_map<std::string, SerializedObject> map, std::string variableName) const
{
    float x, y, z;

    auto iterator = map.find(variableName);
    
    if (iterator != map.end())
    {
        auto vectorMap = (*iterator->second.getMap());

        auto it = vectorMap.begin();

        if (it != vectorMap.end()) {
            x = it->second.getCastedBasicValue<float>();
        }
        else {
            throw FatalVdkError("Error al intentar leer los valores serializados de un Vektor3");
        }


        it++;
        if (it != vectorMap.end()) {
            y = it->second.getCastedBasicValue<float>();
        }
        else {
            throw FatalVdkError("Error al intentar leer los valores serializados de un Vektor3");
        }


        it++;

        if (it != vectorMap.end()) {
            z = it->second.getCastedBasicValue<float>();
        }
        else {
            throw FatalVdkError("Error al intentar leer los valores serializados de un Vektor3");
        }
    }
    else {
        throw FatalVdkError("Error al intentar leer los valores serializados de un Vektor3");
    }


	return Vektor3(x, y, z);
}

vdk_Utils::Katernion Serializable::getKaternion(std::unordered_map<std::string, SerializedObject> map, std::string variableName) const
{
    float e, x, y, z;

    auto iterator = map.find(variableName);
    if (iterator != map.end())
    {
        auto katMap = (*iterator->second.getMap());

        auto it = katMap.begin();

        if (it != katMap.end()) {
            e = it->second.getCastedBasicValue<float>();
        }
        else {
            throw FatalVdkError("Error al intentar leer los valores serializados de un Katernion");
        }


        it++;
        if (it != katMap.end()) {
            x = it->second.getCastedBasicValue<float>();
        }
        else {
            throw FatalVdkError("Error al intentar leer los valores serializados de un Katernion");
        }


        it++;
        if (it != katMap.end()) {
            y = it->second.getCastedBasicValue<float>();
        }
        else {
            throw FatalVdkError("Error al intentar leer los valores serializados de un Katernion");
        }


        it++;
        if (it != katMap.end()) {
            z = it->second.getCastedBasicValue<float>();
        }
        else {
            throw FatalVdkError("Error al intentar leer los valores serializados de un Katernion");
        }

    }
    else {
        throw FatalVdkError("Error al intentar leer los valores serializados de un Katernion");
    }

    return  Katernion(e, x, y, z);
}

    


}