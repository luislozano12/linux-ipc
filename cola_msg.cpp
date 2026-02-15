#include <iostream>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <cstring>
#include <unistd.h>
#include <sys/wait.h>

struct mensaje_t {
    long tipo;
    char texto[100];
};

int main() {
    key_t key = ftok("progfile", 65);
    int msgid = msgget(key, 0666 | IPC_CREAT);

    if (msgid == -1) {
        perror("msgget");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    // hijo = consumidor
    if (pid == 0) {
        mensaje_t msg;

        while (true) {
            // recibe cualquier mensaje de tipo 1
            msgrcv(msgid, &msg, sizeof(msg.texto), 1, 0);

            if (strcmp(msg.texto, "FIN") == 0) {
                std::cout << "Consumidor recibió FIN. Terminando...\n";
                break;
            }

            std::cout << "Consumidor procesó: " << msg.texto << std::endl;
        }

        return 0;
    }

    // padre = productor
    else {
        mensaje_t msg;
        msg.tipo = 1;

        const char* datos[] = {
            "Dato 1",
            "Dato 2",
            "Dato 3",
            "Dato 4"
        };

        for (const char* d : datos) {
            strcpy(msg.texto, d);
            msgsnd(msgid, &msg, sizeof(msg.texto), 0);
            std::cout << "Productor envió: " << msg.texto << std::endl;
            sleep(1); // simula producción
        }

        // da la señal para terminar
        strcpy(msg.texto, "FIN");
        msgsnd(msgid, &msg, sizeof(msg.texto), 0);

        wait(NULL);

        // elimina la cola
        msgctl(msgid, IPC_RMID, NULL);
        std::cout << "Cola eliminada.\n";
    }

    return 0;
}
