#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstring>

void manejar_hijo(int read_fd, int write_fd, int num_hijo) {
    char buffer[100];

    // lee los mensajes del padre
    read(read_fd, buffer, sizeof(buffer));
    std::cout << "Hijo " << num_hijo << " recibió: " << buffer << std::endl;

    // procesa la informacion
    std::string respuesta = "Respuesta del hijo " + std::to_string(num_hijo);

    // manda respuesta al padre
    write(write_fd, respuesta.c_str(), respuesta.size() + 1);
}

int main() {
    int p1[2], h1[2]; // pipes hijo 1
    int p2[2], h2[2]; // pipes hijo 2

    pipe(p1); // padre a hijo1
    pipe(h1); // hijo1 a padre
    pipe(p2); // padre a hijo2
    pipe(h2); // hijo2 a padre

    // se crea al hijo 1
    pid_t pid1 = fork();

    if (pid1 == 0) {
        close(p1[1]); // no escribe a este
        close(h1[0]); // no lee respuesta

        manejar_hijo(p1[0], h1[1], 1);
        return 0;
    }

    // se crea al hijo numero 2
    pid_t pid2 = fork();

    if (pid2 == 0) {
        close(p2[1]);
        close(h2[0]);

        manejar_hijo(p2[0], h2[1], 2);
        return 0;
    }

    // padre = emisor
    close(p1[0]); close(h1[1]);
    close(p2[0]); close(h2[1]);

    // envia los mensajes
    const char* msg1 = "Hola hijo 1";
    const char* msg2 = "Hola hijo 2";

    write(p1[1], msg1, strlen(msg1) + 1);
    write(p2[1], msg2, strlen(msg2) + 1);

    // lee las respuestas
    char buffer[100];

    read(h1[0], buffer, sizeof(buffer));
    std::cout << "Padre recibió: " << buffer << std::endl;

    read(h2[0], buffer, sizeof(buffer));
    std::cout << "Padre recibió: " << buffer << std::endl;

    wait(NULL);
    wait(NULL);

    return 0;
}
