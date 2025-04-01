#pragma once
#ifndef SOUNDEMITTER_H
#define SOUNDEMITTER_H

#include "VDK_EC/Component.h"
#include "../VDK_Utils/Vektor.h"
#include "../VDK_Sound/SoundManager.h"
#include "../VDK_Sound/VDK_Channel.h"


namespace vdk_EC
{
class Transform;
}

/* namespace vdk_Utils
{
class Vektor3;
}*/

namespace vdk_basic_components
{
class SoundEmitter : public vdk_EC::Component
{
public:
    /* void awake() override;

    void start() override;

    void update() override;

    // void onEnable() override;

    // void onDisable() override;

    void onDestroy() override;*/

    void initSerializedFields(std::string soundPath, std::string soundID, float mindistance, float maxdistance,
                              int soundGroup = -1, bool paused = false, bool loop = false);

    inline virtual Component *clone() const override { return new SoundEmitter(*this); }

private:
    float _minDistance;
    float _maxDistance;
    vdk_EC::Transform *_transform;
    vdk_Utils::Vektor3 _pos;

    vdk_sound::VDK_Channel _soundChannel;
    int _soundGroup;
    std::string _soundPath;
    std::string _soundID;
    bool _paused;
    bool _loop;
};


}
#endif // !SOUNDEMITTER_H