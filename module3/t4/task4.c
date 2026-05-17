#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 64
#define MAX_CMDS 32   

int parse_command(char *cmd, char *argv[]) {
    int i = 0;
    char *token = strtok(cmd, " \t\n");
    while (token != NULL && i < MAX_ARGS - 1) {
        argv[i++] = token;
        token = strtok(NULL, " \t\n");
    }
    argv[i] = NULL;
    return i;
}

int split_commands(char *input, char *commands[]) {
    int i = 0;
    char *token = strtok(input, "|");
    while (token != NULL && i < MAX_CMDS) {
        // Убираем пробелы в начале и конце
        while (*token == ' ') token++;
        char *end = token + strlen(token) - 1;
        while (end > token && *end == ' ') end--;
        *(end + 1) = '\0';
        commands[i++] = token;
        token = strtok(NULL, "|");
    }
    return i;
}

int handle_redirections(char *args[], int *in_fd, int *out_fd) {
    int i = 0;
    *in_fd = -1;
    *out_fd = -1;

    while (args[i] != NULL) {
        if (strcmp(args[i], "<") == 0) {
            // Перенаправление ввода из файла
            if (args[i+1] == NULL) {
                fprintf(stderr, "Ошибка: нет файла после '<'\n");
                return -1;
            }
            int fd = open(args[i+1], O_RDONLY);
            if (fd < 0) {
                perror("open infile");
                return -1;
            }
            *in_fd = fd;
            // Удаляем '<' и имя файла из аргументов
            int j = i;
            while (args[j+2] != NULL) {
                args[j] = args[j+2];
                j++;
            }
            args[j] = NULL;
            // продолжаем, т.к. индексы изменились, но i не увеличиваем
        } else if (strcmp(args[i], ">") == 0) {
            // Перенаправление вывода в файл
            if (args[i+1] == NULL) {
                fprintf(stderr, "Ошибка: нет файла после '>'\n");
                return -1;
            }
            int fd = open(args[i+1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0) {
                perror("open outfile");
                return -1;
            }
            *out_fd = fd;
            // Удаляем '>' и имя файла из аргументов
            int j = i;
            while (args[j+2] != NULL) {
                args[j] = args[j+2];
                j++;
            }
            args[j] = NULL;
            // не увеличиваем i, так как массив сдвинулся
        } else {
            i++;
        }
    }
    return 0;
}

// Запуск одной команды (без канала, но с перенаправлениями)
// in_fd, out_fd - дескрипторы для перенаправления 
int run_single_command(char *args[], int in_fd, int out_fd) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return -1;
    }
    if (pid == 0) {
        // Дочерний процесс
        if (in_fd != -1) {
            dup2(in_fd, STDIN_FILENO);
            close(in_fd);
        }
        if (out_fd != -1) {
            dup2(out_fd, STDOUT_FILENO);
            close(out_fd);
        }
        if (strchr(args[0], '/') != NULL)
            execv(args[0], args);
        else
            execvp(args[0], args);
        fprintf(stderr, "%s: команда не найдена\n", args[0]);
        exit(1);
    }
    return pid;
}

// Выполнение конвейера из нескольких команд
void run_pipeline(char *commands[], int cmd_count) {
    int i;
    int prev_fd = -1;   // дескриптор чтения из предыдущего pipe
    int pipefd[2];
    pid_t pids[MAX_CMDS];
    int in_fd, out_fd;

    for (i = 0; i < cmd_count; i++) {
        // Копируем команду, чтобы не портить исходную строку
        char cmd_copy[MAX_CMD_LEN];
        strcpy(cmd_copy, commands[i]);
        char *args[MAX_ARGS];
        parse_command(cmd_copy, args);
        if (args[0] == NULL) {
            fprintf(stderr, "Ошибка: пустая команда\n");
            return;
        }

        // Обрабатываем перенаправления для текущей команды
        if (handle_redirections(args, &in_fd, &out_fd) != 0) {
            return;
        }

        // Для всех, кроме последней команды, создаём pipe
        if (i < cmd_count - 1) {
            if (pipe(pipefd) < 0) {
                perror("pipe");
                return;
            }
        }

        int current_in = -1;
        if (in_fd != -1) {
            current_in = in_fd;
        } else if (i > 0) {
            current_in = prev_fd;
        }

        int current_out = -1;
        if (out_fd != -1) {
            current_out = out_fd;
        } else if (i < cmd_count - 1) {
            current_out = pipefd[1];
        }

        // Создаём дочерний процесс
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            return;
        }
        if (pid == 0) {
            // Дочерний процесс
            if (current_in != -1) {
                dup2(current_in, STDIN_FILENO);
                close(current_in);
            }
            if (current_out != -1) {
                dup2(current_out, STDOUT_FILENO);
                close(current_out);
            }
            // Закрываем все pipe дескрипторы, которые могут быть унаследованы
            if (prev_fd != -1) close(prev_fd);
            if (i < cmd_count - 1) {
                close(pipefd[0]);
                close(pipefd[1]);
            }
            // Запускаем программу
            if (strchr(args[0], '/') != NULL)
                execv(args[0], args);
            else
                execvp(args[0], args);
            fprintf(stderr, "%s: команда не найдена\n", args[0]);
            exit(1);
        } else {
            // Родительский процесс
            pids[i] = pid;
            // Закрываем дескрипторы, которые больше не нужны в родителе
            if (current_in != -1 && current_in != prev_fd) close(current_in);
            if (current_out != -1 && current_out != pipefd[1]) close(current_out);
            if (i > 0 && prev_fd != -1) close(prev_fd);
            if (i < cmd_count - 1) {
                close(pipefd[1]);   // закрываем запись, оставляем чтение для следующей команды
                prev_fd = pipefd[0];
            } else {
                prev_fd = -1;
            }
        }
    }

    // Ожидание всех дочерних процессов
    for (i = 0; i < cmd_count; i++) {
        int status;
        waitpid(pids[i], &status, 0);
    }
}

int main() {
    char input[MAX_CMD_LEN];
    char *commands[MAX_CMDS];

    while (1) {
        printf("myshell> ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\nВыход.\n");
            break;
        }
        input[strcspn(input, "\n")] = '\0';
        if (strlen(input) == 0) continue;

        // Проверка на exit
        char *trim = input;
        while (*trim == ' ') trim++;
        if (strcmp(trim, "exit") == 0 || strcmp(trim, "quit") == 0) {
            break;
        }

        // Разбиваем на команды (разделитель '|')
        int cmd_count = split_commands(input, commands);
        if (cmd_count == 0) continue;

        if (cmd_count == 1) {
            // Одиночная команда без конвейера
            char cmd_copy[MAX_CMD_LEN];
            strcpy(cmd_copy, commands[0]);
            char *args[MAX_ARGS];
            parse_command(cmd_copy, args);
            if (args[0] == NULL) continue;

            int in_fd, out_fd;
            if (handle_redirections(args, &in_fd, &out_fd) != 0) continue;

            pid_t pid = fork();
            if (pid < 0) {
                perror("fork");
                continue;
            }
            if (pid == 0) {
                if (in_fd != -1) dup2(in_fd, STDIN_FILENO);
                if (out_fd != -1) dup2(out_fd, STDOUT_FILENO);
                if (strchr(args[0], '/') != NULL)
                    execv(args[0], args);
                else
                    execvp(args[0], args);
                fprintf(stderr, "%s: команда не найдена\n", args[0]);
                exit(1);
            } else {
                if (in_fd != -1) close(in_fd);
                if (out_fd != -1) close(out_fd);
                waitpid(pid, NULL, 0);
            }
        } else {
            // Конвейер из нескольких команд
            run_pipeline(commands, cmd_count);
        }
    }
    return 0;
}
