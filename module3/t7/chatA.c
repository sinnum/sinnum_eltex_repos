#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <mqueue.h>
#include <errno.h>

#define QUEUE_A "/chat_A"
#define QUEUE_B "/chat_B"
#define MAX_MSG_SIZE 256
#define EXIT_PRIO 1
#define NORMAL_PRIO 5

int main() {
    mqd_t qd_in, qd_out;
    char buffer[MAX_MSG_SIZE];
    unsigned int prio;
    struct mq_attr attr;

    // Удаляем старые очереди
    mq_unlink(QUEUE_A);
    mq_unlink(QUEUE_B);

    attr.mq_flags = 0;
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = MAX_MSG_SIZE;
    attr.mq_curmsgs = 0;SS

    qd_in = mq_open(QUEUE_A, O_CREAT | O_RDONLY, 0666, &attr);
    if (qd_in == (mqd_t)-1) {
        perror("mq_open A");
        exit(1);
    }

    // Ждём появления очереди B (создаётся программой B)
    printf("Ожидание создания очереди %s...\n", QUEUE_B);
    do {
        qd_out = mq_open(QUEUE_B, O_WRONLY);
        if (qd_out == (mqd_t)-1 && errno != ENOENT) {
            perror("mq_open B");
            mq_close(qd_in);
            mq_unlink(QUEUE_A);
            exit(1);
        }
        if (qd_out == (mqd_t)-1) sleep(1);
    } while (qd_out == (mqd_t)-1);
    printf("Очередь %s открыта. Начинаем обмен.\n", QUEUE_B);

    // Первое сообщение B
    snprintf(buffer, MAX_MSG_SIZE, "Hello from A");
    if (mq_send(qd_out, buffer, strlen(buffer)+1, NORMAL_PRIO) == -1) {
        perror("mq_send");
    } else {
        printf("A -> B: %s\n", buffer);
    }

    while (1) {
        // Получаем сообщение от B
        ssize_t bytes = mq_receive(qd_in, buffer, MAX_MSG_SIZE, &prio);
        if (bytes == -1) {
            perror("mq_receive");
            break;
        }
        buffer[bytes] = '\0';
        printf("A <- B: %s (prio=%u)\n", buffer, prio);

        if (prio == EXIT_PRIO) {
            printf("Получен сигнал завершения. Выход.\n");
            break;
        }

        // Отправляем ответ B (пользователь вводит текст)
        printf("Введите ответ для B: ");
        fflush(stdout);
        if (fgets(buffer, MAX_MSG_SIZE, stdin) == NULL) break;
        buffer[strcspn(buffer, "\n")] = '\0';
        if (strcmp(buffer, "exit") == 0) {
            // Отправляем сообщение завершения с низким приоритетом
            snprintf(buffer, MAX_MSG_SIZE, "exit");
            if (mq_send(qd_out, buffer, strlen(buffer)+1, EXIT_PRIO) == -1)
                perror("mq_send exit");
            printf("Отправлен запрос завершения.\n");
            break;
        }
        if (mq_send(qd_out, buffer, strlen(buffer)+1, NORMAL_PRIO) == -1) {
            perror("mq_send response");
            break;
        }
        printf("A -> B: %s\n", buffer);
    }

    // Закрываем и удаляем очередь
    mq_close(qd_in);
    mq_close(qd_out);
    mq_unlink(QUEUE_A);
    printf("Очередь A удалена.\n");
    return 0;
}
