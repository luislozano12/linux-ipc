#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <cstring>

int main() {
    int pipe1[2]; // hijo a Padre
    int pipe2[2]; // padre a hijo

    // se crean ambos pipes
    if (pipe(pipe1) == -1 || pipe(pipe2) == -1) {
        perror("Error al crear pipes");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Error en fork");
        return 1;
    }

    if (pid == 0) {
        // hijo
        close(pipe1[0]); // no lee pipe1
        close(pipe2[1]); // no escribe pipe2

        // envia el mensaje al padre
        const char* msg_hijo = "Hola padre, soy el hijo";
        write(pipe1[1], msg_hijo, strlen(msg_hijo) + 1);

        // lee la respuesta del padre
        char buffer[100];
        read(pipe2[0], buffer, sizeof(buffer));
        std::cout << "Hijo recibió: " << buffer << std::endl;

        close(pipe1[1]);
        close(pipe2[0]);
        return 0;

    } else {
        // padre
        close(pipe1[1]); // no escribe pipe1
        close(pipe2[0]); // no lee pipe2

        // lee el mensaje del hijo
        char buffer[100];
        read(pipe1[0], buffer, sizeof(buffer));
        std::cout << "Padre recibió: " << buffer << std::endl;

        // responde al hijo
        const char* msg_padre = "Hola hijo, aquí tu padre";
        write(pipe2[1], msg_padre, strlen(msg_padre) + 1);

        close(pipe1[0]);
        close(pipe2[1]);
        wait(NULL);
    }

    return 0;
}
