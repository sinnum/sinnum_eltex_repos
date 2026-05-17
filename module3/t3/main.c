#define _CRT_SECURE_NO_WARNINGS
#include "phoneb.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "phonebook.dat"

// удаляет перевод строки
static void inputStr(char *buf, int size) {
    fgets(buf, size, stdin);
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';
}

// очистка входного буфера
static void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// проверка, что строка не пуста (после удаления пробелов)
static int isNotEmpty(const char *str) {
    while (*str == ' ') str++;
    return *str != '\0';
}

int main() {
    // для Windows – поддержка русских букв (опционально)
    system("chcp 1251 > nul");
    system("cls");

    PhoneBook pb;
    initPhoneBook(&pb, DATA_FILE);

    int choice;
    do {
        printf("\n===== Phonebook =====\n");
        printf("1. Add contact\n");
        printf("2. Edit contact\n");
        printf("3. Delete contact\n");
        printf("4. Show all contacts\n");
        printf("5. Find contact\n");
        printf("0. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Error: enter a number.\n");
            clearInput();
            continue;
        }
        clearInput();

        switch (choice) {
            case 1: {
                Contact new_c;
                memset(&new_c, 0, sizeof(Contact));

                printf("Last name: ");
                inputStr(new_c.last_name, MAX_NAME_LEN);
                if (!isNotEmpty(new_c.last_name)) {
                    printf("Last name is required.\n");
                    break;
                }
                printf("First name: ");
                inputStr(new_c.first_name, MAX_NAME_LEN);
                if (!isNotEmpty(new_c.first_name)) {
                    printf("First name is required.\n");
                    break;
                }
                printf("Phone number: ");
                inputStr(new_c.phone, MAX_PHONE_LEN);
                if (!isNotEmpty(new_c.phone)) {
                    printf("Phone number is required.\n");
                    break;
                }

                if (addContact(&pb, &new_c) == 0)
                    printf("Contact added.\n");
                else
                    printf("Error adding contact.\n");
                break;
            }
            case 2: {
                if (pb.size == 0) {
                    printf("No contacts to edit.\n");
                    break;
                }
                printPhoneBook(&pb);
                int idx;
                printf("Enter index to edit: ");
                if (scanf("%d", &idx) != 1) {
                    printf("Invalid input.\n");
                    clearInput();
                    break;
                }
                clearInput();
                if (idx < 0 || idx >= pb.size) {
                    printf("Index out of range.\n");
                    break;
                }
                Contact upd = pb.contacts[idx];
                printf("Enter new data (empty to keep current):\n");

                char buf[MAX_NAME_LEN];
                printf("Last name [%s]: ", upd.last_name);
                inputStr(buf, MAX_NAME_LEN);
                if (isNotEmpty(buf)) strcpy(upd.last_name, buf);

                printf("First name [%s]: ", upd.first_name);
                inputStr(buf, MAX_NAME_LEN);
                if (isNotEmpty(buf)) strcpy(upd.first_name, buf);

                printf("Phone [%s]: ", upd.phone);
                inputStr(buf, MAX_PHONE_LEN);
                if (isNotEmpty(buf)) strcpy(upd.phone, buf);

                if (editContact(&pb, idx, &upd) == 0)
                    printf("Contact updated.\n");
                else
                    printf("Error updating contact.\n");
                break;
            }
            case 3: {
                if (pb.size == 0) {
                    printf("No contacts to delete.\n");
                    break;
                }
                printPhoneBook(&pb);
                int idx;
                printf("Enter index to delete: ");
                if (scanf("%d", &idx) != 1) {
                    printf("Invalid input.\n");
                    clearInput();
                    break;
                }
                clearInput();
                if (idx < 0 || idx >= pb.size) {
                    printf("Index out of range.\n");
                    break;
                }
                if (deleteContact(&pb, idx) == 0)
                    printf("Contact deleted.\n");
                else
                    printf("Error deleting contact.\n");
                break;
            }
            case 4:
                printPhoneBook(&pb);
                break;
            case 5: {
                char last[MAX_NAME_LEN], first[MAX_NAME_LEN];
                printf("Last name: ");
                inputStr(last, MAX_NAME_LEN);
                printf("First name: ");
                inputStr(first, MAX_NAME_LEN);
                int idx = findContact(&pb, last, first);
                if (idx >= 0) {
                    printf("Contact found at index %d:\n", idx);
                    printContact(&pb.contacts[idx]);
                } else {
                    printf("Not found.\n");
                }
                break;
            }
            case 0:
                printf("Exiting. Data saved.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 0);

    destroyPhoneBook(&pb, DATA_FILE);
    return 0;
}
