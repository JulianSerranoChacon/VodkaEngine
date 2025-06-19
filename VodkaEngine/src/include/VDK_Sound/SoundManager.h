#pragma once

#ifndef SOUND_MANAGER_H
#define SOUND_MANAGER_H

#include <unordered_map>
#include <string>
#include <source_location>

namespace vdk_sound
{
class VDK_Channel;
}
#include "Vektor.h"
//#include "checkML.h"

//Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que queramos exportar 

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

typedef enum FMOD_RESULT;

typedef struct FMOD_VECTOR;


namespace vdk_core {

class EngineCore;

}


namespace FMOD{

class System;
typedef unsigned int FMOD_MODE;
class Sound;
class Channel;
class ChannelGroup;

};


namespace vdk_sound {
    //class VDK_Channel;

    /**
    * @brief Metodo interno que comprueba errores
    * @param result Resultado de una operacion realizada usando fmod
    */
    VDK_API void errorCheck(FMOD_RESULT result, bool fatal,const std::string & msg= "",std::source_location location=std::source_location::current());

    /**
     * @brief Enum que define el tipo de sonido que se desea lanzar, puede ser 2D(BIDIMENSIONAL)
     * o 3D (TRIDIMENSIONAL).
     * Default es un sonido Bidimensional.
     */
    VDK_API enum class SOUNDMODE {

        DEFAULT, 
        BIDIMENSIONAL, 
        TRIDIMENSIONAL, 

    };

    /**
     * @brief Clase que se encarga de gestionar la carga, reproduccion de sonidos,
     * además de la gestion de los canales que utilizan.
     */
    VDK_API class SoundManager{

    private:

        // METODOS BASICOS DE CLASE

        /**
         * @brief Metodo que inicializa el sistema de audio del motor
         */
        VDK_API static void init();

        VDK_API void initPriv();

        /**
         * @brief Metodo que libera el sistema de audio del motor
         * @return
         */
        VDK_API static void close();


        /**
        * @brief Metodo necesario para actualizar el audio en cada tick     
        */
        VDK_API void update();


    public:


        /**
         * @brief crea la instancia y los recursos que necesite el singleton
         */
        VDK_API static SoundManager *getInstance();

    


        // METODOS DE SONIDOS

        /**
         * @brief Metodo encargado de Cargar un sonido al motor, no permite la duplicidad de IDs.
         * @param fileName Ruta al archivo que se desea cargar
         * @param soundId Id con el que se identificara al sonido cargado, 
                          al que se llamara desde otros metodos, no se puede repetir.
         * @param soundMode Modo con el que se lanzara el sonido (2D o 3D)
         * @param loop booleano que decide si se desea loopear el audio cargado,
                       se  puede cambiar sin estar en la craga
         */
        VDK_API void addSound(const char *fileName, std::string soundId, SOUNDMODE soundMode = SOUNDMODE::DEFAULT, bool loop = false);

        /**
         * @brief Metodo que lanza a reproducir un sonido empleando la Id con la que fue cargado
         * @param soundId Id del audio que se desea lanzar 
         * @param channel Devuelve un VDK_Channel para metodos que solo afecten a dicho canal
         * @param chanGroup Grupo de canal al que se va a agnadir. Por defecto va a _defaultGroup
         */
        VDK_API VDK_Channel* playSound(std::string soundId, int chanGroup = -1);



        // METODOS DE GRUPOS DE CANALES

        /**
        * @brief Metodo encargado de agnadir un grupo de canales a la lista de grupos
        * @param name Nombre del grupo de canales
        * @param parentChannel Indice del grupo padre en _channelGroupList. Por defecto su padre es _defaultGroup
        */
        VDK_API void addChannelGroup(const char *name, int parentChannel = -1);

        /**
        * @brief Metodo encargado de modificar el volumen para un grupo de canales
        * @param newVol Nuevo volumen. En escala logaritmica
        * @param channelGroup Indice del grupo en _channelGroupList. Por defecto su padre es _defaultGroup
        */
        VDK_API void channelGroupVolume(float newVol, int channelGroup = -1);

        /**
        * @brief Metodo encargado de pausar grupos de canales
        * @param pause Estado de pausa (true = pausado, false = en ejecucion)
        * @param channelGroup Indice del grupo en _channelGroupList. Por defecto su padre es _defaultGroup
        */
        VDK_API void pauseGroup(bool pause, int channelGroup = -1);



        // METODOS DE EMITER Y LISTENER
        /**
        * @brief Metodo para ajustar las distancias minimas y maximas para sonido 3D
        */
        VDK_API void setMinMax3D(float min, float max, std::string soundId);

        /**
         * @brief Devuelve el indice del primer Listener libre que tiene fmod, si alcanzas el maximo
         * numero de listeners que permite utilizar fmod devuelve -1
         * @return 
         */
        VDK_API int getNextListenerIndex();

        /**
         * @brief 
         * @param index Indice del listener a actualizar
         * @param up vector up que apunta hacia arriba del objeto listener
         * @param forward vector que indica a donde esta mirando el listener en funcion de su rotacion
         * @param pos Posicion del listener
         * @param vel velocidad del listener
         * @return 
         */
        VDK_API void updateListenerPosition(int index, vdk_Utils::Vektor3 up,
                                            vdk_Utils::Vektor3 forward, vdk_Utils::Vektor3 pos,
                                            vdk_Utils::Vektor3 vel);

        /**
         * @brief Metodo que borra el listener
         * @param index indice del listener a eliminar
         * @return 
         */
        VDK_API void removeListener(int index);

    private:

        //METODOS

        SoundManager() = default;
        ~SoundManager() = default;

        /**
         * @brief Metodo que traduce un SOUNDMODE propio del motor a un FMODE entendible por Fmod
         * @param soundMode 
         * @return 
         */
        FMOD::FMOD_MODE translateSoundMode(SOUNDMODE soundMode);

        /**
        * @brief Inicializa los grupos de canales para que haya 2 - Musica y SFX
        */
        void defaultChannelSetup();

        FMOD_VECTOR toFmodVector(vdk_Utils::Vektor3 vek);



        //PROPIEDADES

        /**
        * @brief Instancia del singleton de SoundManager
        */
        static SoundManager *_instance;

        /**
         * @brief Parametro system de Fmod
         */
        FMOD::System *_system = nullptr;

        /**
         * @brief Mapa que registra cada sonido con la id con el que fue cargado
         */
        std::unordered_map<std::string, FMOD::Sound *> _soundMap;

        /**
        * @brief Grupo padre para ajustes generales y pausa
        */
        FMOD::ChannelGroup* _defaultGroup = nullptr;

        /**
         * @brief Lista de grupos de canales disponibles. 
         * @brief Por defecto se crean dos grupos: musica [0] y sfx [1]
         */
        std::vector<FMOD::ChannelGroup*> _channelGroupList;

        std::vector<bool> _listeners;


        //CLASES FRIEND

        //para que solo EngineCore puede llamar a init,close y update, y el usuario no pueda hacerlo
        friend vdk_core::EngineCore;

    };

}




#endif