#pragma once

#ifndef UIMANAGER_H
#define UIMANAGER_H

// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

namespace vdk_UI
{

VDK_API class UIManager
{
public:
    // METODOS BASICOS DE CLASE

    /**
     * @brief Metodo que inicializa el sistema de UI del motor
     */
    VDK_API static void init();

    /**
     * @brief Metodo que libera el sistema UI del motor
     * @return
     */
    VDK_API static void close();


private:
    UIManager() = default;
    ~UIManager() = default;

    /**
     * @brief Instancia del singleton de UIManager
     */
    static UIManager* _instance;
};
}

#endif