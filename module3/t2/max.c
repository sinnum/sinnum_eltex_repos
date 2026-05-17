#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Нет аргументов\n");
        return 0;
    }
    int max = INT_MIN;
    for (int i = 1; i < argc; i++) {
        int val = atoi(argv[i]);
        if (val > max)
            max = val;
    }
    printf("max: %d\n", max);
    return 0;
}
