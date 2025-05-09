#include "AudioListener.h"

#include "VDK_EC/Scene.h"
#include <VDK_EC/Transform.h>

#include<VDK_Sound/SoundManager.h>

vdk_basic_components::AudioListener::AudioListener(const AudioListener& other) 
{
    _lastPos = other._lastPos;
}

void vdk_basic_components::AudioListener::onSceneChange(const vdk_EC::Scene* scene)
{
}

void vdk_basic_components::AudioListener::awake()
{

}

void vdk_basic_components::AudioListener::start()
{
    _transform = getGameObject()->getComponent<vdk_EC::Transform>();
    if (_transform == nullptr) {
        throw vdk_Utils::VdkException("Intentando agnadir un listener a un componente sin transform");
    }
}

void vdk_basic_components::AudioListener::update()
{
    vdk_Utils::Vektor3 pos = _transform->getAbsolutePosition();
    vdk_Utils::Vektor3 vel = pos - _lastPos;
    vdk_Utils::Vektor3 up = _transform->up();
    vdk_Utils::Vektor3 forward = _transform->forward();

    vdk_sound::SoundManager::getInstance()->updateListenerPosition(_index, up, forward, pos, vel);

    _lastPos = pos;
}

void vdk_basic_components::AudioListener::onEnable()
{
    _index = vdk_sound::SoundManager::getInstance()->getNextListenerIndex();
}

void vdk_basic_components::AudioListener::onDisable()
{
    vdk_sound::SoundManager::getInstance()->removeListener(_index);
}

void vdk_basic_components::AudioListener::onDestroy()
{
}

VDK_API void vdk_basic_components::AudioListener::initSerializedFields(
    std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{
    
}
