#include "AudioListener.h"

#include "VDK_Sound/SoundManager.h"

#include "VDK_EC/Scene.h"
#include "VDK_EC/GameObject.h"

#include <VDK_EC/Transform.h>

vdk_basic_components::AudioListener::AudioListener(const AudioListener& other) 
{
    _lastPos = other._lastPos;
}

void vdk_basic_components::AudioListener::onSceneChange(const vdk_EC::Scene* scene)
{
}

void vdk_basic_components::AudioListener::awake()
{
    _soundManager = vdk_sound::SoundManager::getInstance();
}

void vdk_basic_components::AudioListener::start()
{
    _transform = getGameObject()->getComponent<vdk_EC::Transform>();
}

void vdk_basic_components::AudioListener::update()
{
    vdk_Utils::Vektor3 pos = _transform->getAbsolutePosition();
    vdk_Utils::Vektor3 vel = pos - _lastPos;
    vdk_Utils::Vektor3 up = _transform->up();
    vdk_Utils::Vektor3 forward = _transform->forward();

    _soundManager->updateListenerPosition(_index, up, forward, pos, vel);

    _lastPos = pos;
}

void vdk_basic_components::AudioListener::onEnable()
{
    _index = _soundManager->getNextListenerIndex();
}

void vdk_basic_components::AudioListener::onDisable()
{
    _soundManager->removeListener(_index);
}

void vdk_basic_components::AudioListener::onDestroy()
{
}

VDK_API void vdk_basic_components::AudioListener::initSerializedFields(
    std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{
    
}
