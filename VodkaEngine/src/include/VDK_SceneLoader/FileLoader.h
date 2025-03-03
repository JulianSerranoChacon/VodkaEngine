#pragma once
#ifndef FILE_LOADER_H
#define FILE_LOADER_H


#include "lua.hpp"
#include "LuaBridge.h"

#include "SceneCreator.h"


namespace vdk_scene_loader {


	
	class FileLoader {


	public:

		FileLoader();

		~FileLoader();

		SceneData loadScene(const char* route);

	private:
		
		
		ComponentData loadComponent(luabridge::LuaRef);

		EntityData loadEntity(luabridge::LuaRef );

		vdk_EC::SerializedObject castTypes(luabridge::LuaRef var, int typeIndex);

		vdk_EC::SerializedObject castTypes(luabridge::LuaRef var, int typeIndex, luabridge::LuaRef values);

		bool isBasic(std::string type);


	};


}


#endif