#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "calc.h"

double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

double divide(double a, double b) {
    if (b == 0) {
        //printf("err: zero div!\n");
        return 0;
    }
    return a / b;
}

void print_menu(MenuItem menu[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d. %s (%c)\n", i + 1, menu[i].name, menu[i].symbol);
    }
    printf("0. exit\n");
    printf("choice ation: ");
}