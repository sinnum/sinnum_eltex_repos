#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 64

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

int main() {
    char input[MAX_CMD_LEN];
    char *args[MAX_ARGS];
    int status;

    while (1) {
        printf("myshell> ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\nВыход.\n");
            break;
        }

        input[strcspn(input, "\n")] = '\0';

        if (strlen(input) == 0)
            continue;

        int argc = parse_command(input, args);
        if (argc == 0)
            continue;

        if (strcmp(args[0], "exit") == 0 || strcmp(args[0], "quit") == 0) {
            break;
        }

        // Создание дочернего процесса
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            continue;
        }

        if (pid == 0) {
            if (strchr(args[0], '/') != NULL) {
                execv(args[0], args);
            } else {
                execvp(args[0], args);
            }
            fprintf(stderr, "%s: команда не найдена\n", args[0]);
            exit(1);
        } else {
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}
