#pragma once

#ifndef CHANGE_SCENE_TEST_H
#define CHANGE_SCENE_TEST_H

#include <VDK_EC/Component.h>
#include <VDK_Input/InputManager.h>

#include <VDK_EC/Scene.h>
#include <VDK_EC/Transform.h>



class ChangeSceneTest : public vdk_EC::Component {


public:
	ChangeSceneTest() {};
	~ChangeSceneTest() {};
	
	void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map) override;

	void awake() override;

	void update() override;

	void onEnable() override;
	void onDisable() override;

	void changeScene(const vdk_input::Action::ActionContext& context);



private:
	vdk_input::Action::ActionCallList::iterator changeSceneActionIt;

	bool changedScene = false;

	Reference<vdk_EC::Transform> myTr;
	Reference<vdk_EC::GameObject> prefabGameObject;
	//Reference<const vdk_EC::Transform> myTrConst;
	


	float initialY = 0.0f;
};




#endif // !CHANGE_SCENE_TEST_H
