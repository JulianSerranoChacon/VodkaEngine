#pragma once

#ifndef SOUND_MAIN_H
#define SOUND_MAIN_H

#include <unordered_map>
#include <string>

//Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que queramos exportar 

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

typedef enum FMOD_RESULT;

namespace FMOD{

class System;
typedef unsigned int FMOD_MODE;
class Sound;
class Channel;
class ChannelGroup;

};

namespace vdk_sound {

    /**
    * @brief Metodo interno que comprueba errores
    * @param result Resultado de una operacion realizada usando fmod
    */
    static void errorCheck(FMOD_RESULT result);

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
     * @brief Clase wrapper de canales que permite directamente pausar y cambiar volumen
     */
    VDK_API class VDK_Channel {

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
            FMOD::Channel* _ch;

    };

    /**
     * @brief Clase que se encarga de gestionar la carga, reproduccion de sonidos,
     * además de la gestion de los canales que utilizan.
     */
    VDK_API class SoundManager{

    public:

        // METODOS BASICOS DE CLASE

        /**
         * @brief Metodo que inicializa el sistema de audio del motor
         */
        VDK_API static void init();

        /**
         * @brief Metodo que libera el sistema de audio del motor
         * @return
         */
        VDK_API static void free();

        /**
         * @brief crea la instancia y los recursos que necesite el singleton
         */
        VDK_API static SoundManager *getInstance();

        /**
         * @brief
         Metodo necesario para actualizar el audio en cada tick         */
        VDK_API void update();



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
        VDK_API void playSound(std::string soundId, VDK_Channel **channel, int chanGroup = -1);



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
    };

}




#endif