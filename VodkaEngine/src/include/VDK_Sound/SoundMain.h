#pragma once

#ifndef SOUND_MAIN_H
#define SOUND_MAIN_H


//Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que queramos exportar 

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

typedef enum FMOD_RESULT;

namespace FMOD
{
class System;
};

namespace vdk_sound {

    VDK_API class SoundManager
    {
    public:
        VDK_API void Update(float deltaTime);

        VDK_API void init();
        VDK_API void free();
    private:
        void ErrorCheck(FMOD_RESULT result);
        FMOD::System *system = nullptr;
        
    };

}




#endif