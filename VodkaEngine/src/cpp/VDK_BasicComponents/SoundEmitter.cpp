#include "SoundEmitter.h"

#include "VDK_Sound/SoundManager.h"
#include "VDK_Sound/VDK_Channel.h"

#include "VDK_EC/Scene.h"
#include "VDK_EC/GameObject.h"

#include <VDK_EC/Transform.h>


void vdk_basic_components::SoundEmitter::awake()
{
    _soundManager = vdk_sound::SoundManager::getInstance();
    _soundChannel = nullptr;
}

void vdk_basic_components::SoundEmitter::start()
{
    _transform = getGameObject()->getComponent<vdk_EC::Transform>();
}

void vdk_basic_components::SoundEmitter::update()
{
    _soundChannel->set3DAtributes(_transform->getAbsolutePosition(),
                                  _lastPos - _transform->getAbsolutePosition());
    _lastPos = _transform->getAbsolutePosition();
}

void vdk_basic_components::SoundEmitter::onEnable()
{
    if(!_paused)
    {
        if(_soundChannel != nullptr)
            _soundChannel->pauseChannel(false);
    }

}

void vdk_basic_components::SoundEmitter::onDisable()
{
    if(!_paused)
    {
        if(_soundChannel != nullptr)
            _soundChannel->pauseChannel(true);
    }

}

void vdk_basic_components::SoundEmitter::onDestroy()
{
    delete _soundChannel;
    _soundChannel = nullptr;
}

VDK_API void vdk_basic_components::SoundEmitter::initSerializedFields(
    std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{
    _soundPath = getValue<std::string>(map, "path");
    _soundID = getValue<std::string>(map, "sId");
    _minDistance = getValue<float>(map, "maxDis");
    _maxDistance = getValue<float>(map, "minDis");
    _soundGroup = getValue<int>(map, "sGroup");
    _paused = getValue<bool>(map, "paused");
    _loop = getValue<bool>(map, "loops");
}

void vdk_basic_components::SoundEmitter::play()
{
    _soundChannel = _soundManager->playSound(_soundID, _soundGroup);
    _paused = false;
}

void vdk_basic_components::SoundEmitter::pause(bool paused)
{
    _paused = paused;

    if(_soundChannel != nullptr)
        _soundChannel->pauseChannel(paused);
}

void vdk_basic_components::SoundEmitter::stop()
{
    if(_soundChannel != nullptr)
        _soundChannel->stopChannel();
}

void vdk_basic_components::SoundEmitter::setVolume(float vol)
{
    if(_soundChannel != nullptr)
        _soundChannel->setChannelVolume(vol);
}

float vdk_basic_components::SoundEmitter::getVolume()
{
    if(_soundChannel != nullptr)
    {
        return _soundChannel->getChannelVolume();
    } else
    {
        return 0;
    }
}
