#include "SoundManager.h"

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



SoundManager* SoundManager::_instance = nullptr;

void SoundManager::init()
{
    if(_instance == nullptr)
    {
        _instance = new SoundManager();

        FMOD_RESULT result;
        result = FMOD::System_Create(&_instance->_system);
        errorCheck(result);

        result = _instance->_system->init(DEFAULT_CHANNELS, FMOD_INIT_NORMAL, 0);
        errorCheck(result);

        _instance->defaultChannelSetup();
    }
}

void SoundManager::free(){

    if(_instance != nullptr)
    {
        FMOD_RESULT result;
        result = _instance->_system->release();
        errorCheck(result);

        delete _instance;
        _instance = nullptr;
    }
}

void SoundManager::update(){
    
    FMOD_RESULT result;
    result = _system->update();
    errorCheck(result);

}

void SoundManager::addSound(const char *fileName, std::string soundId, SOUNDMODE soundMode, bool loop){

    if(_soundMap.count(soundId) > 0)
        return;

    FMOD_RESULT result;
    FMOD::Sound *sound;
    result = _system->createSound(fileName, translateSoundMode(soundMode), 0, &sound);
    errorCheck(result);

    if(loop)
        sound->setMode(FMOD_LOOP_NORMAL);

    _soundMap[soundId] = sound;

}

void SoundManager::playSound(std::string soundId, VDK_Channel **channel, int chanGroup)
{

    if(_soundMap.count(soundId) == 0)
        return;

    FMOD_RESULT result;
    FMOD::Channel* fChannel;

    if(chanGroup < 0){

        result = _system->playSound(_soundMap[soundId], _defaultGroup, false, &fChannel);

    } else {
    
        result = _system->playSound(_soundMap[soundId], _channelGroupList[chanGroup], false, &fChannel);

    }

    (*channel) = new VDK_Channel();
    (*channel)->_ch = fChannel;
    
    errorCheck(result);

}

VDK_API void SoundManager::addChannelGroup(const char *name, int parentChannel)
{
    FMOD_RESULT result;
    FMOD::ChannelGroup *newChannel;

    result = _system->createChannelGroup(name, &newChannel);

    if(parentChannel < 0)
    {
    
        _defaultGroup->addGroup(newChannel);

    } else {

        _channelGroupList[parentChannel]->addGroup(newChannel);

    }

    _channelGroupList.push_back(newChannel);

    errorCheck(result);
}

VDK_API void SoundManager::channelGroupVolume(float newVol, int channelGroup)
{
    FMOD_RESULT result;

    if(channelGroup < 0)
    {
    
        result = _defaultGroup->setVolume(newVol);

    } else {
    
        result = _channelGroupList[channelGroup]->setVolume(newVol);

    }

    errorCheck(result);
}

VDK_API void SoundManager::pauseGroup(bool pause, int channelGroup)
{
    FMOD_RESULT result;

    if(channelGroup < 0)
    {

        result = _defaultGroup->setPaused(pause);

    } else
    {

        result = _channelGroupList[channelGroup]->setPaused(pause);
    }

    errorCheck(result);
}


VDK_API SoundManager *SoundManager::getInstance()
{
    return _instance;
}

static void errorCheck(FMOD_RESULT result){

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
        default:
            mode = FMOD_DEFAULT;
            break;

    }
    return mode;

}

void SoundManager::defaultChannelSetup()
{
    FMOD_RESULT result;

    /* 
    Aqui habra un try - catch con los errores porque podria ser fatal,
    no podriamos modificar ni pausar nada de volumen. 
    No seria un error letal pero si uno que daria algo mas 
    que una simple advertencia, ademas de interrumpir
    la ejecucion de este metodo 
    */
    // Crea el canal padre para el resto de canales
    result = _system->createChannelGroup("default", &_defaultGroup);
    errorCheck(result);

    FMOD::ChannelGroup* music;
    FMOD::ChannelGroup* sfx;

    /* 
    En cambio la creacion de estos dos grupos no es tan critica, 
    asi que si podria ser esto un simple warning 
    */
    // Crea los dos grupos por defecto
    result = _system->createChannelGroup("music", &music);
    errorCheck(result);
    result = _system->createChannelGroup("sfx", &sfx);
    errorCheck(result);

    // Agnade los grupos al grupo padre para que tambien se vean afectados 
    // por los cambios a este
    _defaultGroup->addGroup(music);
    _defaultGroup->addGroup(sfx);

    _channelGroupList.push_back(music);
    _channelGroupList.push_back(sfx);

#ifndef _DEBUG
    std::cout << _channelGroupList.size();
#endif // !_DEBUG
}




void VDK_Channel::pauseChannel(bool paused)
{

    FMOD_RESULT result;

    result = _ch->setPaused(paused);

    errorCheck(result);

}

void VDK_Channel::channelVolume(float newVol)
{

    FMOD_RESULT result;

    result = _ch->setVolume(newVol);

    errorCheck(result);

}

VDK_Channel::VDK_Channel()
{
    
}

} // namespace vdk_sound