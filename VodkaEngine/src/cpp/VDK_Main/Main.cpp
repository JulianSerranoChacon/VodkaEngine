#include <iostream>

#include "VDK_Input/InputMain.h"
#include "VDK_UI/UI_Main.h"
#include "VDK_Render/RenderMain.h"


int main(int argc, char** argv) {


	std::cout << "Hello world from main module (executable)!!!" << '\n';

	vdk_input::helloInput();

	vdk_UI::helloUI();

	vdk_render::helloRender();


	return 0;
}