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
    mq_unlink(QUEUE_B);

    attr.mq_flags = 0;
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = MAX_MSG_SIZE;
    attr.mq_curmsgs = 0;

    // Создаём свою очередь для приёма (B)
    qd_in = mq_open(QUEUE_B, O_CREAT | O_RDONLY, 0666, &attr);
    if (qd_in == (mqd_t)-1) {
        perror("mq_open B");
        exit(1);
    }

    // Открываем очередь A для отправки
    printf("Ожидание создания очереди %s...\n", QUEUE_A);
    do {
        qd_out = mq_open(QUEUE_A, O_WRONLY);
        if (qd_out == (mqd_t)-1 && errno != ENOENT) {
            perror("mq_open A");
            mq_close(qd_in);
            mq_unlink(QUEUE_B);
            exit(1);
        }
        if (qd_out == (mqd_t)-1) sleep(1);
    } while (qd_out == (mqd_t)-1);
    printf("Очередь %s открыта. Ожидание первого сообщения от A.\n", QUEUE_A);

    while (1) {
        // Получаем сообщение от A
        ssize_t bytes = mq_receive(qd_in, buffer, MAX_MSG_SIZE, &prio);
        if (bytes == -1) {
            perror("mq_receive");
            break;
        }
        buffer[bytes] = '\0';
        printf("B <- A: %s (prio=%u)\n", buffer, prio);

        if (prio == EXIT_PRIO) {
            printf("Получен сигнал завершения. Выход.\n");
            break;
        }

        // Отправляем ответ A
        printf("Введите ответ для A: ");
        fflush(stdout);
        if (fgets(buffer, MAX_MSG_SIZE, stdin) == NULL) break;
        buffer[strcspn(buffer, "\n")] = '\0';
        if (strcmp(buffer, "exit") == 0) {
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
        printf("B -> A: %s\n", buffer);
    }

    mq_close(qd_in);
    mq_close(qd_out);
    mq_unlink(QUEUE_B);
    printf("Очередь B удалена.\n");
    return 0;
}
