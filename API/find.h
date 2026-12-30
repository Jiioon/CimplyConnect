#ifndef FIND_H
#define FIND_H

#include "const.h"

void read_line(const char *msg, char *out, int size) {
    printf("%s", msg);
    fflush(stdout);
    if (!fgets(out, size, stdin)) exit(0);
    if (!strchr(out, '\n')) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    out[strcspn(out, "\r\n")] = '\0';
}

int read_int(const char *msg) {
    char buf[20], *end;
    read_line(msg, buf, sizeof buf);
    long n = strtol(buf, &end, 10);
    return (end == buf || *end) ? -1 : (int)n;
}

int ask(const char *msg, char *out, int size) {
    read_line(msg, out, size);
    return strcmp(out, "0") != 0;
}

void main_menu_key(void) {
    while (read_int("\n0. Main Menu\n> ") != 0);
}

void lower(char *s) {
    for (; *s; s++) *s = tolower((unsigned char)*s);
}

unsigned long hash_text(const char *s) {
    unsigned long h = 5381;
    while (*s) h = h * 33 + (unsigned char)*s++;
    return h & 0xffffffffUL;
}

User *find_user_by_email(const char *email) {
    User *u = table[hash_text(email) % TABLE_SIZE];
    while (u && strcmp(u->email, email) != 0) u = u->hashNext;
    return u;
}

User *find_user_by_id(const char *id) {
    User *u = user_list;
    while (u && strcmp(u->id, id) != 0) u = u->next;
    return u;
}

void hash_add(User *u) {
    int i = hash_text(u->email) % TABLE_SIZE;
    u->hashNext = table[i];
    table[i] = u;
}

void hash_remove(User *u) {
    User **p = &table[hash_text(u->email) % TABLE_SIZE];
    while (*p != u) p = &(*p)->hashNext;
    *p = u->hashNext;
}

int has(Node *head, const char *id) {
    for (; head; head = head->next)
        if (strcmp(head->id, id) == 0) return 1;
    return 0;
}

int count_nodes(Node *head) {
    int n = 0;
    for (; head; head = head->next) n++;
    return n;
}

void add_node(Node **head, const char *id) {
    if (has(*head, id)) return;
    while (*head) head = &(*head)->next;
    *head = calloc(1, sizeof(Node));
    snprintf((*head)->id, ID_LENGTH, "%s", id);
}

void remove_node(Node **head, const char *id) {
    while (*head) {
        if (strcmp((*head)->id, id) == 0) {
            Node *old = *head;
            *head = old->next;
            free(old);
            return;
        }
        head = &(*head)->next;
    }
}

#endif
