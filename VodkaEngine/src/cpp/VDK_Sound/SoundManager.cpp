#include "SoundManager.h"

#include <iostream>

#include <fmod.hpp>
#include <fmod_errors.h>
#include <fmod_common.h>

#include "VDK_Channel.h"
#include "VdkException.h"
#include "DebugMain.h"


namespace vdk_sound
{

const int DEFAULT_CHANNELS = 128;

/**
 * Nota: Siempre que haya llamada a un metodo de FMOD hay que comprobar si dan algun error.
 * Esto se va a hacer llamando a ErrorCheck, metodo que ya lanzara el correspondiente error.
 */

SoundManager *SoundManager::_instance = nullptr;

void SoundManager::init()
{
    if(_instance == nullptr)
    {
        vdk_debug::log(vdk_debug::getLoc(), "Inicializando Modulo de Sonido..." );
        SoundManager* temp = new SoundManager();

        try {
            temp->initPriv();
        }
        catch (...) {
            delete temp;
            throw;
        }
        
        _instance = temp;
        vdk_debug::log(vdk_debug::getLoc(), "Modulo de Sonido inicializado" );
    }
}

void SoundManager::initPriv() {
    FMOD_RESULT result;
    result = FMOD::System_Create(&_system);
    errorCheck(result, true);

    result = _system->init(DEFAULT_CHANNELS, FMOD_INIT_NORMAL, 0);
    errorCheck(result, true);

    _listeners = std::vector<bool>(FMOD_MAX_LISTENERS, false);

    defaultChannelSetup();
}

void SoundManager::close()
{

    if(_instance != nullptr)
    {
        vdk_debug::log(vdk_debug::getLoc(), "Cerrando Modulo de Sonido..." );
        FMOD_RESULT result;
        result = _instance->_system->release();

        try {

            errorCheck(result, true);

        }
        catch (vdk_Utils::VdkException& e) {

            delete _instance;
            _instance = nullptr;
            vdk_debug::log(vdk_debug::getLoc(), "Modulo de Sonido cerrado");
            
            throw e;

        }

        delete _instance;
        _instance = nullptr;
        vdk_debug::log(vdk_debug::getLoc(), "Modulo de Sonido cerrado" );
    }
}

void SoundManager::update()
{

    FMOD_RESULT result;
    result = _system->update();
    errorCheck(result, false);
}

void SoundManager::addSound(const char *fileName, std::string soundId, SOUNDMODE soundMode,
                            bool loop)
{

    if(_soundMap.count(soundId) > 0)
        return;

    FMOD_RESULT result;
    FMOD::Sound *sound;
    result = _system->createSound(fileName, translateSoundMode(soundMode), 0, &sound);
    errorCheck(result, true,fileName);

    if(loop)
        sound->setMode(FMOD_LOOP_NORMAL);

    if (sound)
        _soundMap[soundId] = sound;

}

VDK_API VDK_Channel* SoundManager::playSound(std::string soundId, int chanGroup)
{

    if(_soundMap.count(soundId) == 0)
        return nullptr;

    FMOD_RESULT result;
    FMOD::Channel *fChannel;

    if(chanGroup < 0)
    {

        result = _system->playSound(_soundMap[soundId], _defaultGroup, false, &fChannel);

    } else
    {
        try {
            result =
                _system->playSound(_soundMap[soundId], _channelGroupList[chanGroup], false, &fChannel);
        }
        catch (...) {
            vdk_debug::warning(vdk_debug::getLoc(),
                "Error de sonido: El canal por el que querias reproducir el sonido {} no existe.\n"
                "Reproduciendo por el canal por defecto.", soundId);
            result =
                _system->playSound(_soundMap[soundId], _defaultGroup, false, &fChannel);
        }
    }

    errorCheck(result, false);
    
    return new VDK_Channel(fChannel);
}

VDK_API void SoundManager::addChannelGroup(const char *name, int parentChannel)
{
    FMOD_RESULT result;
    FMOD::ChannelGroup *newChannel;

    result = _system->createChannelGroup(name, &newChannel);

    if(parentChannel < 0)
    {

        _defaultGroup->addGroup(newChannel);

    } else
    {
        try {
            _channelGroupList[parentChannel]->addGroup(newChannel);
        }
        catch (...) {
            vdk_debug::warning(vdk_debug::getLoc(),
                "Error de sonido: El canal al cual querias añadir el hijo {} no existe.\n"
                "Heredando del canal por defecto.", name);
            _defaultGroup->addGroup(newChannel);
        }
    }

    _channelGroupList.push_back(newChannel);

    errorCheck(result, false);
}

VDK_API void SoundManager::channelGroupVolume(float newVol, int channelGroup)
{
    FMOD_RESULT result;

    if(channelGroup < 0)
    {

        result = _defaultGroup->setVolume(newVol);

    } else
    {
        try {
            result = _channelGroupList[channelGroup]->setVolume(newVol);
        }
        catch (...) {
            vdk_debug::warning(vdk_debug::getLoc(), "El canal al cual querias cambiar el volumen no existe.");
        }
    }

    errorCheck(result, false);
}

VDK_API void SoundManager::pauseGroup(bool pause, int channelGroup)
{
    FMOD_RESULT result;

    if(channelGroup < 0)
    {

        result = _defaultGroup->setPaused(pause);

    } else
    {
        try {
            result = _channelGroupList[channelGroup]->setPaused(pause);
        }
        catch (...) {
            vdk_debug::warning(vdk_debug::getLoc(), "El canal al cual querias pausar no existe.");
        }
    }

    errorCheck(result, false);
}

VDK_API void SoundManager::setMinMax3D(float min, float max, std::string soundId)
{
    if (_soundMap.count(soundId) == 0)
        return;

    FMOD::Sound* theSound = _soundMap[soundId];
    FMOD_RESULT result;

    result = theSound->set3DMinMaxDistance(min, max);
    errorCheck(result, false);

    result = theSound->setMode(FMOD_3D_LINEARSQUAREROLLOFF);
    errorCheck(result, false);
}

VDK_API int SoundManager::getNextListenerIndex()
{
    for(int i = 0; i < _listeners.size(); i++)
    {
        if(!_listeners[i])
            _listeners[i] = true;
        return i;
    }
    return -1;
}

VDK_API void SoundManager::updateListenerPosition(int index, vdk_Utils::Vektor3 up,
                                                  vdk_Utils::Vektor3 forward,
                                                  vdk_Utils::Vektor3 pos, vdk_Utils::Vektor3 vel)
{
    up.normalize();
    forward.normalize();
    FMOD_VECTOR upp = toFmodVector(up);
    FMOD_VECTOR forw = toFmodVector(forward);
    FMOD_VECTOR poss = toFmodVector(pos);
    FMOD_VECTOR vell = toFmodVector(vel);

    FMOD_RESULT result;

    result = _system->set3DListenerAttributes(index, &poss, &vell, &forw, &upp);

    errorCheck(result, false);
}

VDK_API void SoundManager::removeListener(int index)
{
    _listeners[index] = false;
    updateListenerPosition(index, {999999, 999999, 999999}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0});
}

/* void SoundManager::setSoundAtributes(VDK_Channel chan, vdk_Utils::Vektor3 pos,
                                             vdk_Utils::Vektor3 vel)
{
    
}*/

VDK_API SoundManager *SoundManager::getInstance()
{
    return _instance;
}

VDK_API void errorCheck(FMOD_RESULT result, bool fatal, const std::string& msg , std::source_location location)
{
    if(result != FMOD_OK)
    {
        if (!fatal) 
            vdk_debug::error(std::format("Error de FMOD ({}) {} ",(int) result, FMOD_ErrorString(result))+msg,location);
        else 
            throw vdk_Utils::VdkException(std::format("Error de FMOD ({}) {}", (int)result, FMOD_ErrorString(result)).c_str(), location);
    }
}

FMOD_MODE SoundManager::translateSoundMode(SOUNDMODE soundMode)
{

    FMOD_MODE mode;
    switch(soundMode)
    {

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
    errorCheck(result, true);

    FMOD::ChannelGroup *music;
    FMOD::ChannelGroup *sfx;

    /*
    En cambio la creacion de estos dos grupos no es tan critica,
    asi que si podria ser esto un simple warning
    */
    // Crea los dos grupos por defecto
    result = _system->createChannelGroup("music", &music);
    errorCheck(result, false);
    result = _system->createChannelGroup("sfx", &sfx);
    errorCheck(result, false);

    // Agnade los grupos al grupo padre para que tambien se vean afectados
    // por los cambios a este
    _defaultGroup->addGroup(music);
    _defaultGroup->addGroup(sfx);

    _channelGroupList.push_back(_defaultGroup);
    _channelGroupList.push_back(music);
    _channelGroupList.push_back(sfx);

#ifdef _DEBUG
    vdk_debug::log(vdk_debug::getLoc(), "{}", _channelGroupList.size());
#endif // !_DEBUG
}

FMOD_VECTOR SoundManager::toFmodVector(vdk_Utils::Vektor3 vek)
{
    FMOD_VECTOR vec;
    vec.x = vek.getX();
    vec.y = vek.getY();
    vec.z = vek.getZ();

    return vec;
}
} // namespace vdk_sound