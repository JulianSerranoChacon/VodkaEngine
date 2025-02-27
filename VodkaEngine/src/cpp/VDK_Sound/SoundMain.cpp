#include "SoundMain.h"

#include <iostream>

#include <fmod.hpp>
#include <fmod_errors.h>

// Prueba 12/2/2024

namespace vdk_sound
{
    const int DEFAULT_CHANNELS = 128;
 


/**
void helloSound()
{

    std::cout << "Hello from sound module !!!" << '\n';

    FMOD_RESULT result;
    FMOD::System *system = NULL;

    result = FMOD::System_Create(&system); // Create the main system object.
    if(result != FMOD_OK)
    {
        printf("FMOD error! (%d) %s\n", result, FMOD_ErrorString(result));
        exit(-1);
    }

    result = system->init(512, FMOD_INIT_NORMAL, 0); // Initialize FMOD.
    if(result != FMOD_OK)
    {
        printf("FMOD error! (%d) %s\n", result, FMOD_ErrorString(result));
        exit(-1);
    }

    system->release();
}*/

void SoundManager::init()
{

    FMOD_RESULT result;
    result = FMOD::System_Create(&system);
    ERRCHECK(result);

    result = system->init(DEFAULT_CHANNELS, FMOD_INIT_NORMAL, 0);
    ERRCHECK(result);
}

void SoundManager::free()
{
    FMOD_RESULT result;
    result = system->release();
    ERRCHECK(result);
}

void SoundManager::ERRCHECK(FMOD_RESULT result)
{
    if(result != FMOD_OK)
    {
        printf("FMOD error! (%d) %s\n", result, FMOD_ErrorString(result));
        //std::cout << FMOD_ErrorString(result) << "\n";
        exit(-1);
    }
}

} // namespace vdk_sound