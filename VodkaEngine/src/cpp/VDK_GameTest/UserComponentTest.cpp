#include "UserComponentTest.h"
#include "VDK_Debug/DebugMain.h"

void UserComponentTest::awake()
{


}

void UserComponentTest::start()
{

}

void UserComponentTest::update()
{



}

void UserComponentTest::onDestroy()
{



}

void UserComponentTest::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map)
{

	vdk_EC::SerializedObject aux = map.at("mapExample");

	std::unordered_map<std::string, vdk_EC::SerializedObject> _mapExampleAux = aux.getMap().value();

	for (std::pair<std::string, vdk_EC::SerializedObject> val : _mapExampleAux) {

		_mapExample.insert(std::pair<std::string, int>(val.first, val.second.getCastedBasicValue<int>()));

	}

}
