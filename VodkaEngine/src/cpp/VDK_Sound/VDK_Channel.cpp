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

VDK_API void vdk_sound::VDK_Channel::pauseChannel(bool paused)
{

    FMOD_RESULT result;

    result = _ch->setPaused(paused);

    errorCheck(result);
}

VDK_API void vdk_sound::VDK_Channel::channelVolume(float newVol)
{
    FMOD_RESULT result;

    result = _ch->setVolume(newVol);

    errorCheck(result);
}
