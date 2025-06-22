#pragma once
#ifndef SOUNDEMITTER_H
#define SOUNDEMITTER_H

 #ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "VDK_EC/Component.h"
#include "VDK_Utils/Vektor.h"
#include "VDK_Sound/SoundManager.h"
#include "VDK_Sound/VDK_Channel.h"


namespace vdk_EC
{
class Transform;
}

/* namespace vdk_Utils
{
class Vektor3;
}*/

/* EJEMPLO LUA
{ 
    className = "class vdk_basic_components::SoundEmitter",
    isEnable = true,
    id = 25,
    initializationVariables = {
        {name = "soundPath", value = "assets/sounds/iceCreamTruck.wav", type0 = "string"},
        {name = "sId", value = "0", type0 = "string"},
        {name = "minDis", value = 1, type0 = "float"},
        {name = "maxDis", value = 100, type0 = "float"},
        {name = "sGroup", value = 0, type0 = "int"},
        {name = "paused", value = false, type0 = "bool"},
        {name = "loops", value = true, type0 = "bool"},
        {name = "playOnAwake", value = true, type0 = "bool"}
    }
}
*/
namespace vdk_basic_components
{
/**
 * @brief Componente que emite un sonido a una cierta distancia y desde una determinada posicion.
 */
class SoundEmitter : public vdk_EC::Component
{
public:
    SoundEmitter() = default;

    //TODO: implementar constructor por copia, se usa en el instantiate, asi que debe
    //ser una copia profunda generando un nuevo objeto en el motor de tecnologia correspondiente si es necesario    
    SoundEmitter(const SoundEmitter& other);

    inline virtual Component* clone() const override { 
        return new SoundEmitter(*this); 
    }

    //TODO: implementar onSceneChange, al igual que en el constructor por copia, se debe tener en cuenta 
    //la gestion en la escena de los motores de tecnologia y si es necesario hacer una copia profunda y destruir la instancia original
    void onSceneChange(const vdk_EC::Scene* scene) override;


    void awake() override;

    void start() override;

    void update() override;

    void onEnable() override;

    void onDisable() override;

    void onDestroy() override;

    VDK_API void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map) override;


    /**
     * @brief Metodo que crea un canal por el que reproducir el sonido y lo comienza a reproducir, 
     * en caso de ya estar reproduciendose el sonido, se resetea,
     * borrando la memoria dinamica necesaria
     * @return 
     */
    VDK_API void play();

    /**
     * @brief Metodo que detiene la reproduccion de un sonido sin liberar su memoria 
     * y con la posibilidad de reanudar un sonido pausado
     * @param paused Booleano que indica si se quiere pausaro reanudar
     * @return 
     */
    VDK_API void pause(bool paused);

    /**
     * @brief Metodo que detiene la reproduccion de un sonido liberando su memoria, 
     * no se puede recuperar su reproduccion sin hacer de nuevo un play
     * @return 
     */
    VDK_API void stop();

    /**
     * @brief Metodo que setea el volumen con el que se quiere reproducir el sonido
     * @param vol Volumen al que se quiere setar el volumen
     * @return 
     */
    VDK_API void setVolume(float vol);

    /**
     * @brief Metodo quie retorna el volumen del canal asignado al sonido, 
     * devuelve -1 en caso de que no haya ningun canal asignado al audio
     * @return 
     */
    VDK_API float getVolume();

    /**
    * @brief Metodo que retorna si el sonido hace loop.
    */
    VDK_API bool getLoop();

private:
    float _minDistance = 0;
    float _maxDistance = 0;
    vdk_EC::Transform *_transform = nullptr;
    vdk_Utils::Vektor3 _lastPos;

    vdk_sound::VDK_Channel* _soundChannel = nullptr;
    int _soundGroup = 0;
    std::string _soundPath;
    std::string _soundID;
    bool _paused = false;
    bool _loop = false;
    bool _playOnAwake = false;

    vdk_sound::SoundManager *_soundManager = nullptr;;
};


}
#endif // !SOUNDEMITTER_H