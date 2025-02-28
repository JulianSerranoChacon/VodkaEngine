#include "SoundMain.h"

#include <iostream>

#include <fmod.hpp>
#include <fmod_errors.h>

// Prueba 12/2/2024

namespace vdk_sound{

    const int DEFAULT_CHANNELS = 128;
 
/**
* Nota: Siempre que haya llamada a un método de FMOD hay que comprobar si dan algun error.  
* Esto se va a hacer llamando a ErrorCheck, metodo que ya lanzara el correspondiente error.
*/

void SoundManager::update(float deltaTime){
    
    FMOD_RESULT result;
    result = system->update();
    errorCheck(result);

}

/**
 * @brief Metodo para cargar sonidos
 * @param fileName 
 * @param soundMode 
 */
void SoundManager::addSound(const char *fileName, std::string soundId, SOUNDMODE soundMode){

    if(_soundMap.count(soundId) > 0)
        return;

    FMOD_RESULT result;
    FMOD::Sound *sound;
    result = system->createSound(fileName, translateSoundMode(soundMode), 0, &sound);
    errorCheck(result);
    _soundMap[soundId] = sound;

}

void SoundManager::playSound(std::string soundId){

    if(_soundMap.count(soundId) == 0)
        return;

    FMOD_RESULT result;
    FMOD::Channel *channel;
    
    result = system->playSound(_soundMap[soundId], 0, false, &channel);
    errorCheck(result);

}

void SoundManager::init(){

    FMOD_RESULT result;
    result = FMOD::System_Create(&system);
    errorCheck(result);

    result = system->init(DEFAULT_CHANNELS, FMOD_INIT_NORMAL, 0);
    errorCheck(result);

}

void SoundManager::free(){

    FMOD_RESULT result;
    result = system->release();
    errorCheck(result);

}

void SoundManager::errorCheck(FMOD_RESULT result){

    //ESTE METODO TENEMOS QUE CAMBIARLO A QUE LANZE ERROR CON THROW
    if(result != FMOD_OK)
    {

        printf("FMOD error! (%d) %s\n", result, FMOD_ErrorString(result));
        //std::cout << FMOD_ErrorString(result) << "\n";
        exit(-1);

    }
    
}

FMOD_MODE SoundManager::translateSoundMode(SOUNDMODE soundMode){

    FMOD_MODE mode;
    switch(soundMode){

        case vdk_sound::SOUNDMODE::DEFAULT:
            mode = FMOD_DEFAULT;
            break;
        case vdk_sound::SOUNDMODE::BIDIMENSIONAL:
            mode = FMOD_2D;
            break;
        case vdk_sound::SOUNDMODE::TRIDIMENSIONAL:
            mode = FMOD_3D;
            break;
        case vdk_sound::SOUNDMODE::LOOPON:
            mode = FMOD_LOOP_NORMAL;
            break;
        case vdk_sound::SOUNDMODE::LOOPOF:
            mode = FMOD_LOOP_OFF;
            break;
        default:
            mode = FMOD_DEFAULT;
            break;

    }
    return mode;

}

} // namespace vdk_sound