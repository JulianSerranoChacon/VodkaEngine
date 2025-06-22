#include "SoundEmitter.h"

#include "checkML.h"

#include "VDK_EC/Scene.h"

#include <VDK_EC/Transform.h>
#include <VdkException.h>

vdk_basic_components::SoundEmitter::SoundEmitter(const SoundEmitter& other) {
    _soundPath = other._soundPath;
    _soundID = other._soundID;
    _minDistance = other._minDistance;
    _maxDistance = other._maxDistance;
    _soundGroup = other._soundGroup;
    _paused = other._paused;
    _loop = other._loop;
    _playOnAwake = other._loop;
    _lastPos = other._lastPos;
    _soundChannel = other._soundChannel;
    _soundManager = other._soundManager;
    _transform = new vdk_EC::Transform(*other._transform);
}

void vdk_basic_components::SoundEmitter::onSceneChange(const vdk_EC::Scene* scene)
{
}

void vdk_basic_components::SoundEmitter::awake()
{
    vdk_sound::SoundManager::getInstance()->addSound(_soundPath.c_str(), _soundID, vdk_sound::SOUNDMODE::TRIDIMENSIONAL, _loop);
    vdk_sound::SoundManager::getInstance()->setMinMax3D(_minDistance, _maxDistance, _soundID);
    _soundChannel = nullptr;
}

void vdk_basic_components::SoundEmitter::start()
{
    _transform = getGameObject()->getComponent<vdk_EC::Transform>();
    if (_transform == nullptr) {
        throw vdk_Utils::VdkException("Intentando agnadir un sound emitter a un componente sin transform");
    }

    if (_playOnAwake)
        play();
}

void vdk_basic_components::SoundEmitter::update()
{
    if (_soundChannel != nullptr)
    {
        _soundChannel->set3DAtributes(_transform->getAbsolutePosition(),
            _lastPos - _transform->getAbsolutePosition());
        _lastPos = _transform->getAbsolutePosition();
    }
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
    stop();
	delete _soundChannel;
    _soundChannel = nullptr;
}

VDK_API void vdk_basic_components::SoundEmitter::initSerializedFields(
    std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{
    try
    {
        _soundPath = getValue<std::string>(map, "audioClip");
        _soundID = getValue<int>(map, "audioID");
        _minDistance = getValue<float>(map, "minDistance");
        _maxDistance = getValue<float>(map, "maxDistance");
        _soundGroup = getValue<int>(map, "soundGroup");
        _paused = getValue<bool>(map, "paused");
        _loop = getValue<bool>(map, "loop");
        _playOnAwake = getValue<bool>(map, "playOnAwake");
    }
	catch (vdk_Utils::VdkException e)
	{
		throw;
	}
}

void vdk_basic_components::SoundEmitter::play()
{
    stop();
    if (_soundChannel != nullptr) {
        delete _soundChannel;
    }
    _soundChannel = vdk_sound::SoundManager::getInstance()->playSound(_soundID, _soundGroup);
    _paused = false;

    //Actualiza la posición antes de que empiece a sonar porque si no 
    //suena antes del siguiente update
    _soundChannel->set3DAtributes(_transform->getAbsolutePosition(),
        _lastPos - _transform->getAbsolutePosition());
    _lastPos = _transform->getAbsolutePosition();
}

void vdk_basic_components::SoundEmitter::pause(bool paused)
{
    _paused = paused;

    if(_soundChannel != nullptr && _soundChannel->validChannel())
        _soundChannel->pauseChannel(paused);
}

void vdk_basic_components::SoundEmitter::stop()
{
    _paused = true;

    if(_soundChannel != nullptr && _soundChannel->validChannel())
        _soundChannel->stopChannel();
}

void vdk_basic_components::SoundEmitter::setVolume(float vol)
{
    if(_soundChannel != nullptr && _soundChannel->validChannel())
        _soundChannel->setChannelVolume(vol);
}

float vdk_basic_components::SoundEmitter::getVolume()
{
    if(_soundChannel != nullptr && _soundChannel->validChannel())
    {
        return _soundChannel->getChannelVolume();
    } else
    {
        return -1;
    }
}

VDK_API bool vdk_basic_components::SoundEmitter::getLoop()
{
    return _loop;
}
