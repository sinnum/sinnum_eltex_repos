#pragma once
#define _CRT_SECURE_NO_WARNINGS

#ifndef PHONEB_H
#define PHONEB_H

#include <stdio.h>

#define MAX_NAME_LEN 50
#define MAX_STR_LEN 100

#define FIELD_PATRONYMIC 1
#define FIELD_JOB        2
#define FIELD_POSITION   3
#define FIELD_PHONE      4
#define FIELD_EMAIL      5
#define FIELD_SOCIAL     6
#define FIELD_MESSENGER  7
#define FIELD_END        0

typedef struct ContactNode {
    char last_name[MAX_NAME_LEN];
    char first_name[MAX_NAME_LEN];
    char patronymic[MAX_NAME_LEN];
    char job[MAX_STR_LEN];
    char position[MAX_STR_LEN];
    char phone[20];
    char email[MAX_STR_LEN];
    char social[MAX_STR_LEN];
    char messenger[MAX_STR_LEN];
    struct ContactNode* prev;
    struct ContactNode* next;
} ContactNode;

typedef struct {
    ContactNode* head;
    ContactNode* tail;
    int size;
} PhoneBook;

void initPhoneBook(PhoneBook* pb);
void destroyPhoneBook(PhoneBook* pb);
int addContact(PhoneBook* pb, const ContactNode* c);
int addContactVariadic(PhoneBook* pb, const char* last_name, const char* first_name, ...);
int editContact(PhoneBook* pb, int idx, const ContactNode* new_c);
int deleteContact(PhoneBook* pb, int idx);
int findContacts(PhoneBook* pb, const char* last_name, const char* first_name, int* indices, int max_indices);
ContactNode* getContactByIndex(PhoneBook* pb, int idx);
void printContact(const ContactNode* c);
void printPhoneBook(const PhoneBook* pb);

#endif