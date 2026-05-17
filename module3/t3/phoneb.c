#include "phoneb.h"
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define INIT_CAPACITY 4

static int ensureCapacity(PhoneBook *pb) {
    if (pb->size < pb->capacity) return 0;
    int new_cap = pb->capacity * 2;
    if (new_cap == 0) new_cap = INIT_CAPACITY;
    Contact *new_arr = (Contact *)realloc(pb->contacts, new_cap * sizeof(Contact));
    if (new_arr == NULL) return -1;
    pb->contacts = new_arr;
    pb->capacity = new_cap;
    return 0;
}

// Загружает контакты из файла в телефонную книгу
static void loadFromFile(PhoneBook *pb, const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) return; // файла нет – начинаем с пустой книги

    Contact tmp;
    ssize_t bytes;
    while ((bytes = read(fd, &tmp, sizeof(Contact))) == sizeof(Contact)) {
        if (ensureCapacity(pb) != 0) break;
        pb->contacts[pb->size] = tmp;
        pb->size++;
    }
    close(fd);
}

// Сохраняет все контакты в файл 
static void saveToFile(const PhoneBook *pb, const char *filename) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) return;

    /
    ssize_t written = write(fd, pb->contacts, pb->size * sizeof(Contact));
    (void)written; 
    close(fd);
}


void initPhoneBook(PhoneBook *pb, const char *filename) {
    pb->contacts = (Contact *)malloc(INIT_CAPACITY * sizeof(Contact));
    pb->size = 0;
    pb->capacity = (pb->contacts == NULL) ? 0 : INIT_CAPACITY;

    if (pb->contacts != NULL) {
        loadFromFile(pb, filename);
    }
}

void destroyPhoneBook(PhoneBook *pb, const char *filename) {
    if (pb->contacts) {
        saveToFile(pb, filename);
        free(pb->contacts);
        pb->contacts = NULL;
    }
    pb->size = 0;
    pb->capacity = 0;
}

int addContact(PhoneBook *pb, const Contact *c) {
    if (pb == NULL || c == NULL) return -1;
    if (ensureCapacity(pb) != 0) return -1;
    pb->contacts[pb->size] = *c;
    pb->size++;
    return 0;
}

int editContact(PhoneBook *pb, int idx, const Contact *new_c) {
    if (pb == NULL || new_c == NULL) return -1;
    if (idx < 0 || idx >= pb->size) return -1;
    pb->contacts[idx] = *new_c;
    return 0;
}

int deleteContact(PhoneBook *pb, int idx) {
    if (pb == NULL) return -1;
    if (idx < 0 || idx >= pb->size) return -1;
    for (int i = idx; i < pb->size - 1; i++) {
        pb->contacts[i] = pb->contacts[i + 1];
    }
    pb->size--;
    return 0;
}

int findContact(const PhoneBook *pb, const char *last_name, const char *first_name) {
    if (pb == NULL || last_name == NULL || first_name == NULL) return -1;
    for (int i = 0; i < pb->size; i++) {
        if (strcmp(pb->contacts[i].last_name, last_name) == 0 &&
            strcmp(pb->contacts[i].first_name, first_name) == 0) {
            return i;
        }
    }
    return -1;
}

void printContact(const Contact *c) {
    if (c == NULL) return;
    printf("Last name: %s\n", c->last_name);
    printf("First name: %s\n", c->first_name);
    printf("Phone: %s\n", c->phone);
    printf("------------------------\n");
}

void printPhoneBook(const PhoneBook *pb) {
    if (pb == NULL) return;
    printf("Phonebook (%d contacts)\n", pb->size);
    for (int i = 0; i < pb->size; i++) {
        printf("[%d]\n", i);
        printContact(&pb->contacts[i]);
    }
}
