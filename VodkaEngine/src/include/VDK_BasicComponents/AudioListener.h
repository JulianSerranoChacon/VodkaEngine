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
class AudioListener : public vdk_EC::Component
{
public:

private:

};
}

#endif // !AUDIO_LISTENER
