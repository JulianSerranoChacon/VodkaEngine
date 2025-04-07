#pragma once

#ifndef AUDIO_LISTENER
#define AUDIO_LISTENER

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

namespace vdk_basic_components
{
/**
 * @brief Componente que escucha los sonidos que se emiten teniendo en cuenta la posicion
 * y orientacion del objeto al que este atachado.
 */
class AudioListener : public vdk_EC::Component
{
public:
    void awake() override;

    void start() override;

    void update() override;

    void onEnable() override;

    void onDisable() override;

    void onDestroy() override; 

    VDK_API void initSerializedFields(
        std::unordered_map<std::string, vdk_EC::SerializedObject> const &map) override;

    inline virtual Component *clone() const override { return new AudioListener(*this); }

private:
    vdk_EC::Transform *_transform;

    vdk_sound::SoundManager *_soundManager;

    vdk_Utils::Vektor3 _lastPos;
    int _index;
};
}

#endif // !AUDIO_LISTENER
