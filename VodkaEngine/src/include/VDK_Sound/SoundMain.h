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

    
    VDK_API enum class SOUNDMODE {

        DEFAULT, 
        BIDIMENSIONAL, 
        TRIDIMENSIONAL, 
        LOOPON, 
        LOOPOF

    };

    VDK_API class SoundManager{

    public:
        VDK_API void update(float deltaTime);

        VDK_API void addSound(const char *fileName, std::string soundId, SOUNDMODE soundMode = SOUNDMODE::DEFAULT);
        VDK_API void playSound(std::string soundId);

        VDK_API void init();
        VDK_API void free();

    private:

        void errorCheck(FMOD_RESULT result);
        FMOD::FMOD_MODE translateSoundMode(SOUNDMODE soundMode);

        FMOD::System *system = nullptr;
        std::unordered_map<std::string, FMOD::Sound *> _soundMap;

    };

}




#endif