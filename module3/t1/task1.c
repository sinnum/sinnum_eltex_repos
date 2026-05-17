#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <math.h>

int is_number(const char *str) {
    char *endptr;
    double val = strtod(str, &endptr);
    if (endptr == str || *endptr != '\0')
        return 0;
    if (isinf(val) || isnan(val))
        return 0;
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "err: empty input.\n");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        for (int i = 1; i < argc; i++) {
            if (i % 2 == 1) {
                if (is_number(argv[i])) {
                    double num = strtod(argv[i], NULL);
                    printf("[CHILD] %g -> %g\n", num, num * 2);
                } else {
                    printf("[CHILD] %s\n", argv[i]);
                }
            }
        }
        exit(0);
    } else {
        for (int i = 1; i < argc; i++) {
            if (i % 2 == 0) {
                if (is_number(argv[i])) {
                    double num = strtod(argv[i], NULL);
                    printf("[PARENT] %g -> %g\n", num, num * 2);
                } else {
                    printf("[PARENT] %s\n", argv[i]);
                }
            }
        }
        wait(NULL);
    }

    return 0;
}
