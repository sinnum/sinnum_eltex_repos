#define _CRT_SECURE_NO_WARNINGS
#include "phoneb.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// удаляет перевод строки
static void inputStr(char* buf, int size) {
    fgets(buf, size, stdin);
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';
}

// Очистка входного буфера
static void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Проверка, что строка не пуста (после удаления пробелов)
static int isNotEmpty(const char* str) {
    while (*str == ' ') str++;
    return *str != '\0';
}

int main() {
    system("chcp 1251"); // переходим в консоли на русский язык
    system("cls");

    PhoneBook pb;
    initPhoneBook(&pb);
    int choice;

    do {
        printf("\n===== Phonebook =====\n");
        printf("1. Add contact\n");
        printf("2. Edit contact\n");
        printf("3. Delete contact\n");
        printf("4. Show all contacts\n");
        printf("5. Find contact\n");
        printf("0. Exit\n");
        printf("Choice action: ");

        // Ввод числа с проверкой
        if (scanf("%d", &choice) != 1) {
            printf("err: Enter num.\n");
            clearInput();
            continue;
        }
        clearInput();

        switch (choice) {
        case 1: {
            // Добавление contactа через variadic функцию
            char last_name[MAX_NAME_LEN], first_name[MAX_NAME_LEN];
            printf("Enter lastname: ");
            inputStr(last_name, MAX_NAME_LEN);
            if (!isNotEmpty(last_name)) {
                printf("Lastname is required. contact dont added.\n");
                break;
            }
            printf("Enter firstname: ");
            inputStr(first_name, MAX_NAME_LEN);
            if (!isNotEmpty(first_name)) {
                printf("Firstname is required. contact dont added.\n");
                break;
            }

            // Запрос дополнительных полей
            char patronymic[MAX_NAME_LEN] = "";
            char job[MAX_STR_LEN] = "";
            char position[MAX_STR_LEN] = "";
            char phone[20] = "";
            char email[MAX_STR_LEN] = "";
            char social[MAX_STR_LEN] = "";
            char messenger[MAX_STR_LEN] = "";

            printf("Enter middlename (Enter - skip): ");
            inputStr(patronymic, MAX_NAME_LEN);
            printf("Enter workplace (Enter - skip): ");
            inputStr(job, MAX_STR_LEN);
            printf("Enter position (Enter - skip): ");
            inputStr(position, MAX_STR_LEN);
            printf("Enter number (Enter - skip): ");
            inputStr(phone, 20);
            printf("Enter email (Enter - skip): ");
            inputStr(email, MAX_STR_LEN);
            printf("Enter soclink (Enter - skip): ");
            inputStr(social, MAX_STR_LEN);
            printf("Enter messenger id (Enter - skip): ");
            inputStr(messenger, MAX_STR_LEN);

            // Вызов variadic функции с переменным числом аргументов
            int res = addContactVariadic(&pb, last_name, first_name,
                FIELD_PATRONYMIC, patronymic,
                FIELD_JOB, job,
                FIELD_POSITION, position,
                FIELD_PHONE, phone,
                FIELD_EMAIL, email,
                FIELD_SOCIAL, social,
                FIELD_MESSENGER, messenger,
                FIELD_END);
            if (res == 0) {
                printf("contact successfully added.\n");
            }
            else {
                printf("add err contactа.\n");
            }
            break;
        }
        case 2: {
            // Редактирование contactа
            if (pb.size == 0) {
                printf("no contacts for edit.\n");
                break;
            }
            printPhoneBook(&pb);
            int idx;
            printf("Enter contact index for edit: ");
            if (scanf("%d", &idx) != 1) {
                printf("input err.\n");
                clearInput();
                break;
            }
            clearInput();
            if (idx < 0 || idx >= pb.size) {
                printf("invalid index.\n");
                break;
            }
            // Создаём новый contact на основе существующего и запрашиваем изменения
            Contact new_c = pb.contacts[idx];
            printf("Enter new data (empty to skip):\n");

            char buf[MAX_STR_LEN];
            printf("Lastname [%s]: ", new_c.last_name);
            inputStr(buf, MAX_NAME_LEN);
            if (isNotEmpty(buf)) strcpy(new_c.last_name, buf);

            printf("Firstname [%s]: ", new_c.first_name);
            inputStr(buf, MAX_NAME_LEN);
            if (isNotEmpty(buf)) strcpy(new_c.first_name, buf);

            printf("Middlename [%s]: ", new_c.patronymic);
            inputStr(buf, MAX_NAME_LEN);
            if (isNotEmpty(buf)) strcpy(new_c.patronymic, buf);

            printf("Workplace [%s]: ", new_c.job);
            inputStr(buf, MAX_STR_LEN);
            if (isNotEmpty(buf)) strcpy(new_c.job, buf);

            printf("Position [%s]: ", new_c.position);
            inputStr(buf, MAX_STR_LEN);
            if (isNotEmpty(buf)) strcpy(new_c.position, buf);

            printf("Number [%s]: ", new_c.phone);
            inputStr(buf, 20);
            if (isNotEmpty(buf)) strcpy(new_c.phone, buf);

            printf("Email [%s]: ", new_c.email);
            inputStr(buf, MAX_STR_LEN);
            if (isNotEmpty(buf)) strcpy(new_c.email, buf);

            printf("Soclink [%s]: ", new_c.social);
            inputStr(buf, MAX_STR_LEN);
            if (isNotEmpty(buf)) strcpy(new_c.social, buf);

            printf("Messenger [%s]: ", new_c.messenger);
            inputStr(buf, MAX_STR_LEN);
            if (isNotEmpty(buf)) strcpy(new_c.messenger, buf);

            if (editContact(&pb, idx, &new_c) == 0) {
                printf("contact updated.\n");
            }
            else {
                printf("update err.\n");
            }
            break;
        }
        case 3: {
            // Удаление contactа
            if (pb.size == 0) {
                printf("no contacts for delete.\n");
                break;
            }
            printPhoneBook(&pb);
            int idx;
            printf("Enter contact index for delete: ");
            if (scanf("%d", &idx) != 1) {
                printf("input err.\n");
                clearInput();
                break;
            }
            clearInput();
            if (idx < 0 || idx >= pb.size) {
                printf("invalid index.\n");
                break;
            }
            if (deleteContact(&pb, idx) == 0) {
                printf("contact deleted.\n");
            }
            else {
                printf("delete err.\n");
            }
            break;
        }
        case 4:
            printPhoneBook(&pb);
            break;
        case 5: {
            // Поиск contactов - выводит все совпадения с индексами
            char last_name[MAX_NAME_LEN], first_name[MAX_NAME_LEN];
            printf("Enter Lastname: ");
            inputStr(last_name, MAX_NAME_LEN);
            printf("Enter Firstname: ");
            inputStr(first_name, MAX_NAME_LEN);

            // Массив для хранения индексов найденных contactов
            int indices[100];  // максимум 100 совпадений
            int found_count = findContacts(&pb, last_name, first_name, indices, 100);

            if (found_count > 0) {
                printf("\n========================================\n");
                printf("Contacts find: %d\n", found_count);
                printf("========================================\n");

                // Выводим все найденные contactы с их индексами
                for (int i = 0; i < found_count; i++) {
                    printf("\ncontact #%d (index in array: %d):\n", i + 1, indices[i]);
                    printContact(&pb.contacts[indices[i]]);
                }
            }
            else {
                printf("contacts with Lastname '%s' and firstname '%s' not found.\n", last_name, first_name);
            }
            break;
        }
        case 0:
            printf("Exit.\n");
            break;
        default:
            printf("Invalid choice, retry.\n");
        }
    } while (choice != 0);

    destroyPhoneBook(&pb);
    return 0;
}