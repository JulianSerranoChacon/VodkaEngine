#pragma once


#include <fmod.hpp>
#include <fmod_errors.h>

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif
    /**
 * @brief Clase wrapper de canales que permite directamente pausar y cambiar volumen
 */
VDK_API class VDK_Channel
{

    friend class SoundManager;

public:
    /**
     * @brief Pausa o reanuda el canal
     * @param paused Estado de pausa (true = pausado, false = en ejecucion)
     */
    VDK_API void pauseChannel(bool paused);

    /**
     * @brief Cambia el sonido del canal
     * @param newVol Establece el nuevo volumen a este valor
     */
    VDK_API void channelVolume(float newVol);

private:
    VDK_Channel();
    FMOD::Channel *_ch;
};
