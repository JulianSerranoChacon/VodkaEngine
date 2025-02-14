#include "RenderMain.h"

#include <iostream>

#include "OgreRoot.h"

namespace vdk_render {


void helloRender() {

	Ogre::Root* root = new Ogre::Root();
	root->initialise(true);

	std::cout << "Hello from render module !!!" << '\n';
}

}