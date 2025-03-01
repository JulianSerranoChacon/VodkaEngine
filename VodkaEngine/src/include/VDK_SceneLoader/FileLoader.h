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

		SceneData LoadScene(const char* route);

	private:
		
		
		ComponentData LoadComponent(luabridge::LuaRef);

		EntityData LoadEntity(luabridge::LuaRef );




	};


}


#endif