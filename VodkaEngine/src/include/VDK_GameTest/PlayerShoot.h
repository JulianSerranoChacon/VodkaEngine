#pragma once

#ifndef PLAYER_SHOOT_H
#define PLAYER_SHOOT_H

#include "VDK_EC/Scene.h"

class PlayerShoot : public vdk_EC::Component
{
public:
	void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map) override;

	void onEnable() override;

	void Shoot();
private:
	std::string _prefabName;
};

#endif // !PLAYER_SHOOT_H