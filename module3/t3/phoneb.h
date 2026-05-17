#ifndef PHONEB_H
#define PHONEB_H

#include <stdio.h>

#define MAX_NAME_LEN 50
#define MAX_PHONE_LEN 20

// упрощённая структура контакта
typedef struct {
    char last_name[MAX_NAME_LEN];
    char first_name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
} Contact;

// телефонная книга динамический массив контактов
typedef struct {
    Contact *contacts;   // указатель на массив
    int size;            // количество контактов
    int capacity;        // ёмкость массива
} PhoneBook;

// Инициализация (загружает данные из файла)
void initPhoneBook(PhoneBook *pb, const char *filename);

// Уничтожение (сохраняет данные в файл и освобождает память)
void destroyPhoneBook(PhoneBook *pb, const char *filename);

// Добавление контакта
int addContact(PhoneBook *pb, const Contact *c);

// Редактирование контакта по индексу
int editContact(PhoneBook *pb, int idx, const Contact *new_c);

// Удаление контакта по индексу
int deleteContact(PhoneBook *pb, int idx);

// Поиск первого контакта по фамилии и имени (возвращает индекс или -1)
int findContact(const PhoneBook *pb, const char *last_name, const char *first_name);

// Вывод одного контакта
void printContact(const Contact *c);

// Вывод всей книги
void printPhoneBook(const PhoneBook *pb);

#endif
