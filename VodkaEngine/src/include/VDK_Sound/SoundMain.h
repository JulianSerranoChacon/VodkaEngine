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

};

namespace vdk_sound {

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
     * @brief Clase que se encarga de gestionar la carga, reproducción de sonidos,
     * además de la gestión de los canales que utilizan.
     */
    VDK_API class SoundManager{

    public:

        /**
         * @brief
         Método necesario para actualizar el audio en cada tick         */
        VDK_API void update();

        /**
         * @brief Método encargado de Cargar un sonido al motor, no permite la duplicidad de IDs.
         * @param fileName Ruta al archivo que se desea cargar
         * @param soundId Id con el que se identificará al sonido cargado, 
                          al que se llamará desde otros métodos, no se puede repetir.
         * @param soundMode Modo con el que se lanzará el sonido (2D o 3D)
         * @param loop booleano que decide si se desea loopear el audio cargado,
                       se  puede cambiar sin estar en la craga
         */
        VDK_API void addSound(const char *fileName, std::string soundId, SOUNDMODE soundMode = SOUNDMODE::DEFAULT, bool loop = false);

        /**
         * @brief método que lanza a reproducir un sonido empleando la Id con la que fue cargado
         * @param soundId Id del audio que se desea lanzar 
         */
        VDK_API void playSound(std::string soundId);

        /**
         * @brief Método que inicializa el sistema de audio del motor
         */
        VDK_API void init();

        /**
         * @brief Método que libera el sistema de audio del motor
         * @return 
         */
        VDK_API void free();

    private:

        /**
         * @brief Método interno que comprueba errores
         * @param result Resultado de una operación realizada usando fmod
         */
        void errorCheck(FMOD_RESULT result);

        /**
         * @brief Método que traduce un SOUNDMODE propio del motor a un FMODE entendible por Fmod
         * @param soundMode 
         * @return 
         */
        FMOD::FMOD_MODE translateSoundMode(SOUNDMODE soundMode);

        /**
         * @brief Parámetro system de Fmod
         */
        FMOD::System *system = nullptr;

        /**
         * @brief Mapa que registra cada sonido con la id con el que fue cargado
         */
        std::unordered_map<std::string, FMOD::Sound *> _soundMap;

    };

}




#endif