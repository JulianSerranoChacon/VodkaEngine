#include "VDK_Channel.h"
#include <fmod.hpp>
#include <fmod_errors.h>

#include "SoundManager.h"

#include "Vektor.h"
#include "checkML.h"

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

    errorCheck(result, false);
}

VDK_API void vdk_sound::VDK_Channel::setChannelVolume(float newVol)
{
    FMOD_RESULT result;

    result = _ch->setVolume(newVol);

    errorCheck(result, false);
}

VDK_API float vdk_sound::VDK_Channel::getChannelVolume()
{
    FMOD_RESULT result;

    float vol = 0;

    result = _ch->getVolume(&vol);

    errorCheck(result, false);

    return vol;
}

VDK_API void vdk_sound::VDK_Channel::stopChannel()
{
    FMOD_RESULT result;

    result = _ch->stop();

    errorCheck(result, false);
}

VDK_API void vdk_sound::VDK_Channel::set3DAtributes(vdk_Utils::Vektor3 pos, vdk_Utils::Vektor3 vel)
{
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
