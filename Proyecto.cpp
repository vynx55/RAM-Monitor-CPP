#include <iostream> 
#include <Windows.h> 
#include <iomanip>  
#include <Lmcons.h>

int main() {

    // --- CONFIGURACIÓN INICIAL ---
    // Obtenemos el nombre de usuario una sola vez fuera del bucle para ahorrar recursos.
    char username[UNLEN + 1];
    DWORD username_len = UNLEN + 1;
    std::string saludoIncial = "Usuario";

    if (GetUserNameA(username, &username_len)) {
        saludoIncial = username;
    }

    // --- BUCLE PRINCIPAL DE MONITOREO ---
    // El programa se ejecutará indefinidamente hasta que se cierre la consola.
    while (true) {

        // 1. CAPTURA DE DATOS DEL SISTEMA
        MEMORYSTATUSEX estadoMemoria;
        estadoMemoria.dwLength = sizeof(estadoMemoria);

        if (GlobalMemoryStatusEx(&estadoMemoria)) {

            // Limpiamos la pantalla antes de imprimir nuevos datos para evitar duplicados.
            system("cls");

            // 2. PROCESAMIENTO Y CONVERSIÓN
            // Convertimos de bytes a GB dividiendo por 1024^3 (KB, MB, GB).
            double ramTotal = estadoMemoria.ullTotalPhys / (1024.0 * 1024.0 * 1024.0);
            double ramLibre = estadoMemoria.ullAvailPhys / (1024.0 * 1024.0 * 1024.0);
            double ramUso = ramTotal - ramLibre;
            int porcentaje = (ramUso / ramTotal) * 100;

            // 3. INTERFAZ DE USUARIO (SALIDA)
            std::cout << "============================================" << std::endl;
            std::cout << "Hola, " << saludoIncial << std::endl;
            std::cout << "============================================" << std::endl;

            // Mostramos los datos con 2 decimales para mayor precisión visual.
            std::cout << "RAM Total:      " << std::fixed << std::setprecision(2) << ramTotal << " GB" << std::endl;
            std::cout << "RAM en Uso:     " << ramUso << " GB" << std::endl;
            std::cout << "RAM Disponible: " << ramLibre << " GB" << std::endl;

            // Barra de carga: cada "|" representa un 5% de uso (100 / 20 palitos).
            std::cout << "Carga: [" << porcentaje << "%] ";
            for (int i = 0; i < porcentaje / 5; i++) std::cout << "|";
            std::cout << std::endl;

            // 4. LÓGICA DE ALERTA Y ESTADO
            std::string alerta = "NIVEL DE CARGA ALTO: Optimiza el sistema.";
            std::string normal = "Sistema estable.";

            if (porcentaje >= 50) {
                system("color 04"); // Rojo para advertencia.
                std::cout << alerta << std::endl;
            }
            else {
                system("color 07"); // Blanco/Gris para estado normal.
                std::cout << normal << std::endl;
            }
        }

        // Pausa de 2 segundos (2000ms) para no saturar el uso del CPU.
        Sleep(2000);
    }

    return 0;
}