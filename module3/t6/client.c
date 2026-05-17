#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <errno.h>

#define SERVER_TYPE  10L
#define TEXT_SIZE    256

typedef struct {
    long mtype;
    int  sender;
    char text[TEXT_SIZE];
} Message;

int msgid = -1;
int my_id = 0;
pid_t reader_pid = 0;

// Завершение клиента: убиваем читающий процесс
void client_exit(int signo) {
    if (reader_pid > 0) kill(reader_pid, SIGTERM);
    printf("\nКлиент %d завершён.\n", my_id);
    exit(0);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Использование: %s <номер_клиента (20,30,...)>\n", argv[0]);f
        exit(1);
    }
    my_id = atoi(argv[1]);
    if (my_id < 20 || my_id % 10 != 0) {
        fprintf(stderr, "Номер клиента должен быть 20,30,40,...\n");
        exit(1);
    }

    key_t key = ftok(".", 'm');
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    msgid = msgget(key, 0666);
    if (msgid == -1) {
        perror("msgget. Возможно, сервер не запущен");
        exit(1);
    }

    printf("Клиент %d запущен. Для выхода введите 'shutdown'\n", my_id);
    signal(SIGINT, client_exit);
    signal(SIGTERM, client_exit);

    // Создаём дочерний процесс для чтения сообщений из очереди
    reader_pid = fork();
    if (reader_pid == -1) {
        perror("fork");
        exit(1);
    }

    if (reader_pid == 0) {
        // Дочерний процесс: читает сообщения, адресованные этому клиенту
        Message msg;
        while (1) {
            ssize_t len = msgrcv(msgid, &msg, sizeof(msg) - sizeof(long), my_id, 0);
            if (len == -1) {
                if (errno == EINTR) continue;
                perror("msgrcv reader");
                break;
            }
            printf("\r[Клиент %d]: %s\n> ", msg.sender, msg.text);
            fflush(stdout);
        }
        exit(0);
    } else {
        // Родительский процесс: читает ввод пользователя и отправляет серверу
        char buffer[TEXT_SIZE];
        while (1) {
            printf("> ");
            fflush(stdout);
            if (fgets(buffer, sizeof(buffer), stdin) == NULL) break;
            // Удаляем символ новой строки
            buffer[strcspn(buffer, "\n")] = '\0';
            if (strlen(buffer) == 0) continue;

            Message out;
            out.mtype = SERVER_TYPE;   // отправляем серверу
            out.sender = my_id;
            strncpy(out.text, buffer, TEXT_SIZE - 1);
            out.text[TEXT_SIZE - 1] = '\0';

            if (msgsnd(msgid, &out, sizeof(out) - sizeof(long), 0) == -1) {
                perror("msgsnd");
                break;
            }

            if (strcmp(buffer, "shutdown") == 0) {
                printf("Отключение...\n");
                break;
            }
        }
        // Завершаем дочерний процесс и выходим
        kill(reader_pid, SIGTERM);
        client_exit(0);
    }

    return 0;
}
