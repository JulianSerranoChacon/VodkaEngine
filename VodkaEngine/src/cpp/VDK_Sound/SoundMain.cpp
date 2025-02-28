#include "SoundMain.h"

#include <iostream>

#include <fmod.hpp>
#include <fmod_errors.h>

// Prueba 12/2/2024

namespace vdk_sound
{

    const int DEFAULT_CHANNELS = 128;
 
/**
* Nota: Siempre que haya llamada a un método de FMOD hay que comprobar si dan algun error.  
* Esto se va a hacer llamando a ErrorCheck, metodo que ya lanzara el correspondiente error.
*/

void SoundManager::Update(float deltaTime)
{
    
    FMOD_RESULT result;
    result = system->update();
    ErrorCheck(result);

}

void SoundManager::init()
{

    FMOD_RESULT result;
    result = FMOD::System_Create(&system);
    ErrorCheck(result);

    result = system->init(DEFAULT_CHANNELS, FMOD_INIT_NORMAL, 0);
    ErrorCheck(result);

}

void SoundManager::free()
{

    FMOD_RESULT result;
    result = system->release();
    ErrorCheck(result);

}

void SoundManager::ErrorCheck(FMOD_RESULT result)
{

    //ESTE METODO TENEMOS QUE CAMBIARLO A QUE LANZE ERROR CON THROW
    if(result != FMOD_OK)
    {

        printf("FMOD error! (%d) %s\n", result, FMOD_ErrorString(result));
        //std::cout << FMOD_ErrorString(result) << "\n";
        exit(-1);

    }

}

} // namespace vdk_sound