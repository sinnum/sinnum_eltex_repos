// phoneb.c
#include "phoneb.h"
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define INIT_CAPACITY 4

void initPhoneBook(PhoneBook* pb) {
    pb->contacts = (Contact*)malloc(INIT_CAPACITY * sizeof(Contact));
    pb->size = 0;
    pb->capacity = (pb->contacts == NULL) ? 0 : INIT_CAPACITY;
}

void destroyPhoneBook(PhoneBook* pb) {
    if (pb->contacts) {
        free(pb->contacts);
        pb->contacts = NULL;
    }
    pb->size = 0;
    pb->capacity = 0;
}

static int ensureCapacity(PhoneBook* pb) {
    if (pb->size < pb->capacity) return 0;
    int new_cap = pb->capacity * 2;
    if (new_cap == 0) new_cap = INIT_CAPACITY;
    Contact* new_arr = (Contact*)realloc(pb->contacts, new_cap * sizeof(Contact));
    if (new_arr == NULL) return -1;
    pb->contacts = new_arr;
    pb->capacity = new_cap;
    return 0;
}

int addContact(PhoneBook* pb, const Contact* c) {
    if (pb == NULL || c == NULL) return -1;
    if (ensureCapacity(pb) != 0) return -1;
    pb->contacts[pb->size] = *c;
    pb->size++;
    return 0;
}

int addContactVariadic(PhoneBook* pb, const char* last_name, const char* first_name, ...) {
    if (pb == NULL || last_name == NULL || first_name == NULL) return -1;
    Contact new_c;
    strncpy(new_c.last_name, last_name, MAX_NAME_LEN - 1);
    new_c.last_name[MAX_NAME_LEN - 1] = '\0';
    strncpy(new_c.first_name, first_name, MAX_NAME_LEN - 1);
    new_c.first_name[MAX_NAME_LEN - 1] = '\0';
    new_c.patronymic[0] = '\0';
    new_c.job[0] = '\0';
    new_c.position[0] = '\0';
    new_c.phone[0] = '\0';
    new_c.email[0] = '\0';
    new_c.social[0] = '\0';
    new_c.messenger[0] = '\0';

    va_list args;
    va_start(args, first_name);
    int field;
    while ((field = va_arg(args, int)) != FIELD_END) {
        const char* value = va_arg(args, const char*);
        if (value == NULL) continue;
        switch (field) {
        case FIELD_PATRONYMIC:
            strncpy(new_c.patronymic, value, MAX_NAME_LEN - 1);
            new_c.patronymic[MAX_NAME_LEN - 1] = '\0';
            break;
        case FIELD_JOB:
            strncpy(new_c.job, value, MAX_STR_LEN - 1);
            new_c.job[MAX_STR_LEN - 1] = '\0';
            break;
        case FIELD_POSITION:
            strncpy(new_c.position, value, MAX_STR_LEN - 1);
            new_c.position[MAX_STR_LEN - 1] = '\0';
            break;
        case FIELD_PHONE:
            strncpy(new_c.phone, value, 19);
            new_c.phone[19] = '\0';
            break;
        case FIELD_EMAIL:
            strncpy(new_c.email, value, MAX_STR_LEN - 1);
            new_c.email[MAX_STR_LEN - 1] = '\0';
            break;
        case FIELD_SOCIAL:
            strncpy(new_c.social, value, MAX_STR_LEN - 1);
            new_c.social[MAX_STR_LEN - 1] = '\0';
            break;
        case FIELD_MESSENGER:
            strncpy(new_c.messenger, value, MAX_STR_LEN - 1);
            new_c.messenger[MAX_STR_LEN - 1] = '\0';
            break;
        default:
            // неизвестное поле игнорируем
            break;
        }
    }
    va_end(args);
    return addContact(pb, &new_c);
}

int editContact(PhoneBook* pb, int idx, const Contact* new_c) {
    if (pb == NULL || new_c == NULL) return -1;
    if (idx < 0 || idx >= pb->size) return -1;
    pb->contacts[idx] = *new_c;
    return 0;
}

int deleteContact(PhoneBook* pb, int idx) {
    if (pb == NULL) return -1;
    if (idx < 0 || idx >= pb->size) return -1;
    // сдвигаем элементы влево
    for (int i = idx; i < pb->size - 1; i++) {
        pb->contacts[i] = pb->contacts[i + 1];
    }
    pb->size--;
    return 0;
}

int findContact(PhoneBook* pb, const char* last_name, const char* first_name) {
    if (pb == NULL || last_name == NULL || first_name == NULL) return -1;
    for (int i = 0; i < pb->size; i++) {
        if (strcmp(pb->contacts[i].last_name, last_name) == 0 &&
            strcmp(pb->contacts[i].first_name, first_name) == 0) {
            return i;
        }
    }
    return -1;
}

void printContact(const Contact* c) {
    if (c == NULL) return;
    printf("Lastname: %s\n", c->last_name);
    printf("Firstname: %s\n", c->first_name);
    if (c->patronymic[0]) printf("Middlename: %s\n", c->patronymic);
    if (c->job[0]) printf("Workplace: %s\n", c->job);
    if (c->position[0]) printf("Position: %s\n", c->position);
    if (c->phone[0]) printf("Number: %s\n", c->phone);
    if (c->email[0]) printf("Email: %s\n", c->email);
    if (c->social[0]) printf("Soclink: %s\n", c->social);
    if (c->messenger[0]) printf("Messenger: %s\n", c->messenger);
    printf("------------------------\n");
}

void printPhoneBook(const PhoneBook* pb) {
    if (pb == NULL) return;
    printf("Phonebook (all contacts: %d)\n", pb->size);
    for (int i = 0; i < pb->size; i++) {
        printf("[%d]\n", i);
        printContact(&pb->contacts[i]);
    }
}

int findContacts(PhoneBook* pb, const char* last_name, const char* first_name, int* indices, int max_indices) {
    if (pb == NULL || last_name == NULL || first_name == NULL || indices == NULL) return -1;

    int found_count = 0;
    for (int i = 0; i < pb->size && found_count < max_indices; i++) {
        if (strcmp(pb->contacts[i].last_name, last_name) == 0 &&
            strcmp(pb->contacts[i].first_name, first_name) == 0) {
            indices[found_count] = i;
            found_count++;
        }
    }
    return found_count;
}