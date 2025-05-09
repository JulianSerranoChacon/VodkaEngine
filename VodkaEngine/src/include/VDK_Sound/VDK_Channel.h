#pragma once
#ifndef VDK_CHANNEL_H
#define VDK_CHANNEL_H

 #ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

namespace FMOD
{
class Channel;

}; // namespace FMOD

namespace vdk_Utils
{
class Vektor3;
};

namespace vdk_sound
{
    /**
 * @brief Clase wrapper de canales que permite directamente pausar y cambiar volumen
 */
VDK_API class VDK_Channel
{
    //friend class SoundManager;

public:
    VDK_API VDK_Channel();
    VDK_API VDK_Channel(FMOD::Channel *ch);

    VDK_API ~VDK_Channel();

    VDK_API bool validChannel();
    
    /**
     * @brief Pausa o reanuda el canal, no libera la memoria y se puede reactivar
     * @param paused Estado de pausa (true = pausado, false = en ejecucion)
     */
    VDK_API void pauseChannel(bool paused);

    /**
     * @brief Cambia el volumen del canal
     * @param newVol Establece el nuevo volumen a este valor
     */
    VDK_API void setChannelVolume(float newVol);

    /**
    * @brief Devuelve el volumen del canal
    */
    VDK_API float getChannelVolume();

    /**
     * @brief Metodo que detiene la ejecución de un sonido y libera la memoria que utilizaba
     * @return 
     */
    VDK_API void stopChannel();

    /**
     * @brief Metodo que setea los valores necesarios para que fmod reproduzca un sonido tridimensional
     * a partir de una posicion y con una velocidad asignada.
     * @param pos Posicion del objeto que emite el sonido
     * @param vel velocidad del objeto que emite el sonido
     * @return 
     */
    VDK_API void set3DAtributes(vdk_Utils::Vektor3 pos, vdk_Utils::Vektor3 vel);

private:
    bool channelPlaying();

    FMOD::Channel *_ch = nullptr;
};

} // namespace vdk_sound
#endif