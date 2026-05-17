// phoneb.c
#include "phoneb.h"
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

void initPhoneBook(PhoneBook* pb) {
    pb->head = NULL;
    pb->tail = NULL;
    pb->size = 0;
}

void destroyPhoneBook(PhoneBook* pb) {
    ContactNode* current = pb->head;
    while (current != NULL) {
        ContactNode* next = current->next;
        free(current);
        current = next;
    }
    pb->head = NULL;
    pb->tail = NULL;
    pb->size = 0;
}

// Функция сравнения для упорядочивания (сначала по фамилии, потом по имени)
static int compareContacts(const ContactNode* a, const ContactNode* b) {
    int cmp = strcmp(a->last_name, b->last_name);
    if (cmp != 0) return cmp;
    return strcmp(a->first_name, b->first_name);
}

// Вставка в упорядоченный список
static int insertOrdered(PhoneBook* pb, ContactNode* new_node) {
    if (pb == NULL || new_node == NULL) return -1;

    // Если список пуст
    if (pb->head == NULL) {
        pb->head = new_node;
        pb->tail = new_node;
        new_node->prev = NULL;
        new_node->next = NULL;
        pb->size++;
        return 0;
    }

    // Ищем позицию для вставки
    ContactNode* current = pb->head;
    while (current != NULL && compareContacts(new_node, current) > 0) {
        current = current->next;
    }

    // Вставка в начало
    if (current == pb->head) {
        new_node->next = pb->head;
        new_node->prev = NULL;
        pb->head->prev = new_node;
        pb->head = new_node;
    }
    // Вставка в конец
    else if (current == NULL) {
        new_node->prev = pb->tail;
        new_node->next = NULL;
        pb->tail->next = new_node;
        pb->tail = new_node;
    }
    // Вставка в середину
    else {
        new_node->prev = current->prev;
        new_node->next = current;
        current->prev->next = new_node;
        current->prev = new_node;
    }

    pb->size++;
    return 0;
}

int addContact(PhoneBook* pb, const ContactNode* c) {
    if (pb == NULL || c == NULL) return -1;

    // Создаем новый узел
    ContactNode* new_node = (ContactNode*)malloc(sizeof(ContactNode));
    if (new_node == NULL) return -1;

    // Копируем данные
    *new_node = *c;
    new_node->prev = NULL;
    new_node->next = NULL;

    return insertOrdered(pb, new_node);
}

int addContactVariadic(PhoneBook* pb, const char* last_name, const char* first_name, ...) {
    if (pb == NULL || last_name == NULL || first_name == NULL) return -1;

    ContactNode new_node;
    strncpy(new_node.last_name, last_name, MAX_NAME_LEN - 1);
    new_node.last_name[MAX_NAME_LEN - 1] = '\0';
    strncpy(new_node.first_name, first_name, MAX_NAME_LEN - 1);
    new_node.first_name[MAX_NAME_LEN - 1] = '\0';
    new_node.patronymic[0] = '\0';
    new_node.job[0] = '\0';
    new_node.position[0] = '\0';
    new_node.phone[0] = '\0';
    new_node.email[0] = '\0';
    new_node.social[0] = '\0';
    new_node.messenger[0] = '\0';
    new_node.prev = NULL;
    new_node.next = NULL;

    va_list args;
    va_start(args, first_name);
    int field;
    while ((field = va_arg(args, int)) != FIELD_END) {
        const char* value = va_arg(args, const char*);
        if (value == NULL) continue;
        switch (field) {
        case FIELD_PATRONYMIC:
            strncpy(new_node.patronymic, value, MAX_NAME_LEN - 1);
            new_node.patronymic[MAX_NAME_LEN - 1] = '\0';
            break;
        case FIELD_JOB:
            strncpy(new_node.job, value, MAX_STR_LEN - 1);
            new_node.job[MAX_STR_LEN - 1] = '\0';
            break;
        case FIELD_POSITION:
            strncpy(new_node.position, value, MAX_STR_LEN - 1);
            new_node.position[MAX_STR_LEN - 1] = '\0';
            break;
        case FIELD_PHONE:
            strncpy(new_node.phone, value, 19);
            new_node.phone[19] = '\0';
            break;
        case FIELD_EMAIL:
            strncpy(new_node.email, value, MAX_STR_LEN - 1);
            new_node.email[MAX_STR_LEN - 1] = '\0';
            break;
        case FIELD_SOCIAL:
            strncpy(new_node.social, value, MAX_STR_LEN - 1);
            new_node.social[MAX_STR_LEN - 1] = '\0';
            break;
        case FIELD_MESSENGER:
            strncpy(new_node.messenger, value, MAX_STR_LEN - 1);
            new_node.messenger[MAX_STR_LEN - 1] = '\0';
            break;
        default:
            break;
        }
    }
    va_end(args);

    return addContact(pb, &new_node);
}

ContactNode* getContactByIndex(PhoneBook* pb, int idx) {
    if (pb == NULL || idx < 0 || idx >= pb->size) return NULL;

    ContactNode* current = pb->head;
    for (int i = 0; i < idx && current != NULL; i++) {
        current = current->next;
    }
    return current;
}

int editContact(PhoneBook* pb, int idx, const ContactNode* new_c) {
    if (pb == NULL || new_c == NULL) return -1;

    ContactNode* old_node = getContactByIndex(pb, idx);
    if (old_node == NULL) return -1;

    // Создаем новый узел с обновленными данными
    ContactNode* updated_node = (ContactNode*)malloc(sizeof(ContactNode));
    if (updated_node == NULL) return -1;

    *updated_node = *new_c;

    // Удаляем старый узел
    if (deleteContact(pb, idx) != 0) {
        free(updated_node);
        return -1;
    }

    // Вставляем обновленный узел
    int res = insertOrdered(pb, updated_node);
    if (res != 0) {
        free(updated_node);
    }
    return res;
}

int deleteContact(PhoneBook* pb, int idx) {
    if (pb == NULL) return -1;

    ContactNode* to_delete = getContactByIndex(pb, idx);
    if (to_delete == NULL) return -1;

    // Перенастраиваем указатели соседей
    if (to_delete->prev != NULL) {
        to_delete->prev->next = to_delete->next;
    }
    else {
        pb->head = to_delete->next;
    }

    if (to_delete->next != NULL) {
        to_delete->next->prev = to_delete->prev;
    }
    else {
        pb->tail = to_delete->prev;
    }

    free(to_delete);
    pb->size--;
    return 0;
}

int findContacts(PhoneBook* pb, const char* last_name, const char* first_name, int* indices, int max_indices) {
    if (pb == NULL || last_name == NULL || first_name == NULL || indices == NULL) return -1;

    int found_count = 0;
    int current_idx = 0;
    ContactNode* current = pb->head;

    while (current != NULL && found_count < max_indices) {
        if (strcmp(current->last_name, last_name) == 0 &&
            strcmp(current->first_name, first_name) == 0) {
            indices[found_count] = current_idx;
            found_count++;
        }
        current = current->next;
        current_idx++;
    }
    return found_count;
}

void printContact(const ContactNode* c) {
    if (c == NULL) return;
    printf("lastname: %s\n", c->last_name);
    printf("firstname: %s\n", c->first_name);
    if (c->patronymic[0]) printf("middlename: %s\n", c->patronymic);
    if (c->job[0]) printf("workplace: %s\n", c->job);
    if (c->position[0]) printf("position: %s\n", c->position);
    if (c->phone[0]) printf("number: %s\n", c->phone);
    if (c->email[0]) printf("Email: %s\n", c->email);
    if (c->social[0]) printf("soclink: %s\n", c->social);
    if (c->messenger[0]) printf("messenger id: %s\n", c->messenger);
    printf("------------------------\n");
}

void printPhoneBook(const PhoneBook* pb) {
    if (pb == NULL) return;
    printf("Phonebook (all contacts: %d)\n", pb->size);
    int idx = 0;
    ContactNode* current = pb->head;
    while (current != NULL) {
        printf("[%d]\n", idx);
        printContact(current);
        current = current->next;
        idx++;
    }
}