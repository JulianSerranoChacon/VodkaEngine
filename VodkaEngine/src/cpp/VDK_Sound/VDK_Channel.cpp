#include "VDK_Channel.h"
#include <fmod.hpp>
#include <fmod_errors.h>

#include "SoundManager.h"

vdk_sound::VDK_Channel::VDK_Channel()
{
}

vdk_sound::VDK_Channel::VDK_Channel(FMOD::Channel *ch) : _ch(ch) 
{
    
}

vdk_sound::VDK_Channel::~VDK_Channel()
{
    _ch = nullptr;
}

VDK_API bool vdk_sound::VDK_Channel::validChannel()
{
    return _ch != nullptr && channelPlaying();
}

VDK_API void vdk_sound::VDK_Channel::pauseChannel(bool paused)
{

    FMOD_RESULT result;

    if (_ch != nullptr && channelPlaying()) {
        result = _ch->setPaused(paused);

        errorCheck(result, false);
    }
}

VDK_API void vdk_sound::VDK_Channel::setChannelVolume(float newVol)
{
    FMOD_RESULT result;

    if (_ch != nullptr && channelPlaying()) {
        result = _ch->setVolume(newVol);

        errorCheck(result, false);
    }    
}

VDK_API float vdk_sound::VDK_Channel::getChannelVolume()
{
    FMOD_RESULT result;

    if (_ch != nullptr && channelPlaying()) {
        float vol = 0;

        result = _ch->getVolume(&vol);

        errorCheck(result, false);

        return vol;
    }
    return 0;
}

VDK_API void vdk_sound::VDK_Channel::stopChannel()
{
    FMOD_RESULT result;

    if (_ch != nullptr && channelPlaying()) {
        result = _ch->stop();

        errorCheck(result, false);
    }
}

VDK_API void vdk_sound::VDK_Channel::set3DAtributes(vdk_Utils::Vektor3 pos, vdk_Utils::Vektor3 vel)
{
    if (_ch != nullptr && channelPlaying()) {
        FMOD_VECTOR poss;
        poss.x = pos.getX();
        poss.y = pos.getY();
        poss.z = pos.getZ();

        FMOD_VECTOR vell;
        vell.x = vel.getX();
        vell.y = vel.getY();
        vell.z = vel.getZ();

        FMOD_RESULT result;

        result = _ch->set3DAttributes(&poss, &vell);
        errorCheck(result, false);
            
    }
}

bool vdk_sound::VDK_Channel::channelPlaying()
{
    bool playing;
    _ch->isPlaying(&playing);
    return &playing;
}
