#include <iostream>
#include <csignal> // Para signal() y las constantes SIGINT, etc.
#include <unistd.h>
#include <cstdlib> // Para exit()

// Función que se ejecuta cuando el proceso recibe una señal
void manejador(int signum) {
    // Identificamos qué señal llegó
    if (signum == SIGINT) {
        std::cout << "\n[Manejador] SIGINT (" << signum << ") capturada correctamente." << std::endl;
        std::cout << "Terminando el programa de forma limpia..." << std::endl;
        exit(0); // Salida limpia con Ctrl+C
    }
    else if (signum == SIGUSR1) {
        std::cout << "\n[Manejador] SIGUSR1 (" << signum << ") recibida." << std::endl;
        std::cout << "Mensaje personalizado para SIGUSR1." << std::endl;
    }
    else if (signum == SIGUSR2) {
        std::cout << "\n[Manejador] SIGUSR2 (" << signum << ") recibida." << std::endl;
        std::cout << "Mensaje diferente para SIGUSR2." << std::endl;
    }
}

int main() {
    // Registrar el manejador: "Cuando llegue una señal, ejecuta la función manejador"

    // SIGINT es la señal que envía la terminal con Ctrl+C
    signal(SIGINT, manejador);

    // Registrar señales definidas por el usuario
    signal(SIGUSR1, manejador); // Señal definida por el usuario 1
    signal(SIGUSR2, manejador); // Señal definida por el usuario 2

    std::cout << "Proceso en espera (PID: " << getpid() << ")." << std::endl;
    std::cout << "Envía señales con:" << std::endl;
    std::cout << "kill -SIGUSR1 " << getpid() << std::endl;
    std::cout << "kill -SIGUSR2 " << getpid() << std::endl;
    std::cout << "Ctrl+C para SIGINT..." << std::endl;

    // El proceso se queda haciendo nada, esperando una señal externa
    while (true) {
        sleep(1);
    }

    return 0;
}
