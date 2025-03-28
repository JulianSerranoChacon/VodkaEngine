#include "SceneStarter.h"
#include "VDK_EC/Scene.h"

vdk_scene_loader::SceneStarter::SceneStarter()
{

}

vdk_scene_loader::SceneStarter::~SceneStarter()
{

}

void vdk_scene_loader::SceneStarter::startScene(vdk_EC::Scene* scene)
{
	
	scene->awakeAllComponents();
	scene->startAllComponents();
	scene->enableCheckAllComponents();

}
