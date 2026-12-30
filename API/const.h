#ifndef CONST_H
#define CONST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#ifdef _WIN32
#include <direct.h>
#define CHDIR(d) _chdir(d)
#define MAKEDIR(d) _mkdir(d)
#define CLEAR "cls"
#else
#include <sys/stat.h>
#include <unistd.h>
#define CHDIR(d) chdir(d)
#define MAKEDIR(d) mkdir(d, 0755)
#define CLEAR "clear"
#endif

#define LEN 50
#define BIO_LEN 150
#define ID_LENGTH 9
#define TABLE_SIZE 101

typedef struct Node {
    char id[ID_LENGTH];
    struct Node *next;
} Node;

typedef struct User {
    char id[ID_LENGTH];
    char name[LEN], email[LEN], phone[LEN];
    char bio[BIO_LEN], institution[LEN], birthdate[LEN], workplace[LEN], region[LEN];
    unsigned long password;
    Node *friends, *requests;
    int level;
    struct User *next, *hashNext;
} User;

User *user_list = NULL;
User *table[TABLE_SIZE];

#endif
