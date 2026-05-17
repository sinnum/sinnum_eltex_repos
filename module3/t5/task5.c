#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>
#include <string.h>

volatile sig_atomic_t quit_flag = 0;   // флаг завершения
volatile sig_atomic_t sigint_count = 0; // счётчик SIGINT
int log_fd = -1;

void signal_handler(int sig) {
    if (sig == SIGINT) {
        sigint_count++;
        const char msg[] = "Signal SIGINT received and processed\n";
        write(log_fd, msg, sizeof(msg) - 1);
        if (sigint_count >= 3) {
            quit_flag = 1;            // запрос на завершение
        }
    } else if (sig == SIGQUIT) {
        const char msg[] = "Signal SIGQUIT received and processed\n";
        write(log_fd, msg, sizeof(msg) - 1);
    }
}

int main() {
    // Открываем файл для записи (создаётся/перезаписывается)
    log_fd = open("output.log", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (log_fd == -1) {
        perror("open");
        return 1;
    }

    // Устанавливаем обработчик для SIGINT и SIGQUIT
    struct sigaction sa;
    sa.sa_handler = signal_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;                  // без специальных флагов
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGQUIT, &sa, NULL);

    int counter = 1;
    while (!quit_flag) {
        char buf[32];
        int len = snprintf(buf, sizeof(buf), "%d\n", counter);
        write(log_fd, buf, len);      // запись текущего значения счётчика
        counter++;
        sleep(1);                     // пауза 1 секунда
    }

    close(log_fd);
    printf("Program terminated normally after third SIGINT.\n");
    return 0;
}
