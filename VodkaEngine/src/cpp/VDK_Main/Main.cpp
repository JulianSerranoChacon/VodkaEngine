#include <iostream>

#include "VDK_Input/InputMain.h"
#include "VDK_UI/UI_Main.h"
#include "VDK_Render/RenderMain.h"
#include "VDK_Physics/PhysicsMain.h"
#include "VDK_Sound/SoundMain.h"
#include "VDK_Scripting/ScriptingMain.h"

int main(int argc, char** argv) {


	std::cout << "Hello world from main module (executable)!!!" << '\n';

	vdk_input::helloInput();

	vdk_UI::helloUI();

	vdk_render::helloRender();

	vdk_physics::helloPhysics();

	vdk_sound::helloSound();

	vdk_scripting::helloScripting();

	return 0;
}