#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <errno.h>

#define SERVER_TYPE  10L
#define MAX_CLIENTS  100
#define TEXT_SIZE    256

// Структура сообщения
typedef struct {
    long mtype;          // тип получателя (для сервера = 10, для клиента = номер клиента)
    int  sender;         // номер отправителя (свой приоритет)
    char text[TEXT_SIZE];// текст сообщения
} Message;

int msgid = -1;
int active_clients[MAX_CLIENTS];
int client_count = 0;

// Удаление очереди при завершении сервера
void cleanup(int signo) {
    if (msgid != -1) {
        msgctl(msgid, IPC_RMID, NULL);
        printf("\nСервер завершён, очередь удалена.\n");
    }
    exit(0);
}

// Добавление клиента в список активных
void add_client(int num) {
    for (int i = 0; i < client_count; i++)
        if (active_clients[i] == num) return; // уже есть
    if (client_count < MAX_CLIENTS) {
        active_clients[client_count++] = num;
        printf("Клиент %d подключился. Активных: %d\n", num, client_count);
    }
}

// Удаление клиента из списка
void remove_client(int num) {
    for (int i = 0; i < client_count; i++) {
        if (active_clients[i] == num) {
            for (int j = i; j < client_count - 1; j++)
                active_clients[j] = active_clients[j+1];
            client_count--;
            printf("Клиент %d отключился. Активных: %d\n", num, client_count);
            return;
        }
    }
}

// Рассылка сообщения всем активным клиентам, кроме отправителя
void broadcast(Message *msg, int sender) {
    for (int i = 0; i < client_count; i++) {
        int dest = active_clients[i];
        if (dest == sender) continue; // не отправляем обратно отправителю
        Message out = *msg;
        out.mtype = dest;              // адресат – клиент
        out.sender = sender;
        if (msgsnd(msgid, &out, sizeof(out) - sizeof(long), 0) == -1) {
            perror("msgsnd broadcast");
        }
    }
}

int main() {
    key_t key = ftok(".", 'm');
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    msgid = msgget(key, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    printf("Сервер запущен. Очередь создана. PID: %d\n", getpid());
    signal(SIGINT, cleanup);
    signal(SIGTERM, cleanup);

    Message recv_msg;
    while (1) {
        // Принимаем сообщение, адресованное серверу (тип 10)
        ssize_t len = msgrcv(msgid, &recv_msg, sizeof(recv_msg) - sizeof(long), SERVER_TYPE, 0);
        if (len == -1) {
            if (errno == EINTR) continue;
            perror("msgrcv");
            break;
        }

        int sender = recv_msg.sender;
        // Если клиент не в списке – добавляем
        add_client(sender);

        if (strcmp(recv_msg.text, "shutdown") == 0) {
            // Клиент просит отключить его от рассылки
            remove_client(sender);
        } else {
            // Рассылаем сообщение всем активным (кроме отправителя)
            broadcast(&recv_msg, sender);
            printf("Переслано сообщение от %d: %s\n", sender, recv_msg.text);
        }
    }

    cleanup(0);
    return 0;
}
