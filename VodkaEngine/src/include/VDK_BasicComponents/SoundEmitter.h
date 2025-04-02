#pragma once
#ifndef SOUNDEMITTER_H
#define SOUNDEMITTER_H

 #ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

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
    void awake() override;

    void start() override;

    void update() override;

    void onEnable() override;

    void onDisable() override;

    void onDestroy() override;

    /* VDK_API void initSerializedFields(std::string soundPath, std::string soundID,
                                           float mindistance,
                                      float maxdistance, int soundGroup = -1, bool paused = false,
                                      bool loop = false);*/

    VDK_API void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map) override;

    inline virtual Component *clone() const override { return new SoundEmitter(*this); }


    VDK_API void play();

    VDK_API void pause(bool paused);

    VDK_API void stop();

    VDK_API void setVolume(float vol);

    VDK_API float getVolume();

private:
    float _minDistance;
    float _maxDistance;
    vdk_EC::Transform *_transform;
    vdk_Utils::Vektor3 _lastPos;

    vdk_sound::VDK_Channel* _soundChannel;
    int _soundGroup;
    std::string _soundPath;
    std::string _soundID;
    bool _paused;
    bool _loop;

    vdk_sound::SoundManager *_soundManager;
};


}
#endif // !SOUNDEMITTER_H