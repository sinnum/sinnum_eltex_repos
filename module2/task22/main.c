#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "calc.h"

void buffercl() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    MenuItem menu[] = {
        {"add", '+', add},
        {"substract", '-', subtract},
        {"multiply", '*', multiply},
        {"divide", '/', divide},
        {"minn", 'm', add}
    };

    int menu_size = sizeof(menu) / sizeof(menu[0]);
    int choice;
    double a, b, result;
    int scanned;

    while (1) {
        print_menu(menu, menu_size);
        scanned = scanf("%d", &choice);

        if (scanned != 1) {
            printf("input err!\n\n");
            buffercl();
            continue;
        }

        if (choice == 0) {
            break;
        }

        if (choice < 1 || choice > menu_size) {
            printf("no valid choice\n\n");
            continue;
        }

        printf("enter two nums: ");
        scanned = scanf("%lf %lf", &a, &b);
        if (scanned != 2) {
            printf("input err\n");
            buffercl();
            continue;
        }

        result = menu[choice - 1].function(a, b);

        printf("%.2f %c %.2f = %.4f\n\n",
            a, menu[choice - 1].symbol, b, result);
    }

    return 0;
}