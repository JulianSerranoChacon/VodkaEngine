#include "SoundMain.h"

#include <iostream>

#include <fmod.h>

// Prueba 12/2/2024

namespace vdk_sound {


	void helloSound() {

		std::cout << "Hello from sound module !!!" << '\n';

		/*FMOD_RESULT result;
		FMOD_SYSTEM* system = NULL;

		result = FMOD_System_Create(&system);      // Create the main system object.
		if (result != FMOD_OK)
		{
			printf("FMOD error! (%d) %s\n", result, FMOD_ErrorString(result));
			exit(-1);
		}

		result = system->init(512, FMOD_INIT_NORMAL, 0);    // Initialize FMOD.
		if (result != FMOD_OK)
		{
			printf("FMOD error! (%d) %s\n", result, FMOD_ErrorString(result));
			exit(-1);
		}*/
	}

}
