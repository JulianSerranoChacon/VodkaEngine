#include <fstream>
#include <iostream>
#include <chrono>

  
#include "EngineCore.h"
//#include <VDK_Utils/checkML.h>


bool useMainLoop = true;

// !TEMPORAL!: llamar a esto si se quiere hacer testeo directamente de funciones sin usar el bucle principal
void dirtyTest();

int main(int argc, char **argv)
{
    if (!useMainLoop) {
        dirtyTest();
        return 0;
    }
    
    //Dejo comentado esto del engineCore de abajo hasta que sepamos como manejarnos bien con eso,
    //despues de hacer las pruebas de funcionamiento de nuestros componentes

    //sino... usar el main loop de verdad
    vdk_main::EngineCore engineCore;
    
    engineCore.initEngine();

    engineCore.loadGame();

    engineCore.runEngine();

    engineCore.freeGame();

    engineCore.freeEngine();

   
    return 0;
}




//de momento tiene lo que tenia antes el main, editar a gusto
void dirtyTest()
{
   
}
