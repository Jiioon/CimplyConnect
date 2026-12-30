#ifndef READ_WRITE_H
#define READ_WRITE_H

#include "find.h"

void save_user(User *u) {
    char file_name[40];
    snprintf(file_name, sizeof file_name, "users/%s.txt", u->id);
    FILE *f = fopen(file_name, "w");
    if (!f) {
        printf("Could not save user.\n");
        return;
    }
    fprintf(f, "Name: %s\nEmail: %s\nPassword: %lu\nPhone: %s\n", u->name, u->email, u->password, u->phone);
    fprintf(f, "Bio: %s\nInstitution: %s\nBirthdate: %s\nWorkplace: %s\nRegion: %s\n", u->bio, u->institution, u->birthdate, u->workplace, u->region);
    for (Node *n = u->friends; n; n = n->next) fprintf(f, "Friend: %s\n", n->id);
    for (Node *n = u->requests; n; n = n->next) fprintf(f, "Request: %s\n", n->id);
    fclose(f);
}

void save_index(void) {
    FILE *f = fopen("users/index.txt", "w");
    if (!f) return;
    for (User *u = user_list; u; u = u->next) fprintf(f, "%s\n", u->id);
    fclose(f);
}

int read_field(const char *line, const char *key, char *out, int size) {
    size_t n = strlen(key);
    if (strncmp(line, key, n) != 0) return 0;
    snprintf(out, size, "%s", line + n);
    return 1;
}

void load_user(const char *id) {
    char file_name[40], line[200], temp[LEN];
    snprintf(file_name, sizeof file_name, "users/%s.txt", id);
    FILE *f = fopen(file_name, "r");
    if (!f) return;

    User *u = calloc(1, sizeof(User));
    snprintf(u->id, ID_LENGTH, "%s", id);
    while (fgets(line, sizeof line, f)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (read_field(line, "Name: ", u->name, LEN)) continue;
        if (read_field(line, "Email: ", u->email, LEN)) continue;
        if (read_field(line, "Phone: ", u->phone, LEN)) continue;
        if (read_field(line, "Bio: ", u->bio, BIO_LEN)) continue;
        if (read_field(line, "Institution: ", u->institution, LEN)) continue;
        if (read_field(line, "Birthdate: ", u->birthdate, LEN)) continue;
        if (read_field(line, "Workplace: ", u->workplace, LEN)) continue;
        if (read_field(line, "Region: ", u->region, LEN)) continue;
        if (read_field(line, "Password: ", temp, LEN)) u->password = strtoul(temp, NULL, 10);
        else if (read_field(line, "Friend: ", temp, LEN)) add_node(&u->friends, temp);
        else if (read_field(line, "Request: ", temp, LEN)) add_node(&u->requests, temp);
    }
    fclose(f);

    u->next = user_list;
    user_list = u;
    hash_add(u);
}

void load_all(void) {
    char id[ID_LENGTH];
    MAKEDIR("users");
    MAKEDIR("posts");
    FILE *f = fopen("users/index.txt", "r");
    if (!f) return;
    while (fscanf(f, "%8s", id) == 1) load_user(id);
    fclose(f);
}

void save_post(const char *id, const char *post) {
    char file_name[40], stamp[30];
    time_t now = time(NULL);
    strftime(stamp, sizeof stamp, "%Y-%m-%d %H:%M", localtime(&now));
    snprintf(file_name, sizeof file_name, "posts/%s_posts.txt", id);
    FILE *f = fopen(file_name, "a");
    if (!f) {
        printf("Could not save post.\n");
        return;
    }
    fprintf(f, "%s | %s\n", stamp, post);
    fclose(f);
    printf("Post added.\n");
}

void load_posts(const char *id) {
    char file_name[40], line[400];
    int i = 1;
    snprintf(file_name, sizeof file_name, "posts/%s_posts.txt", id);
    FILE *f = fopen(file_name, "r");
    if (!f) {
        printf("No posts yet.\n");
        return;
    }
    while (fgets(line, sizeof line, f)) printf("%d. %s", i++, line);
    fclose(f);
}

void delete_files(const char *id) {
    char file_name[40];
    snprintf(file_name, sizeof file_name, "users/%s.txt", id);
    remove(file_name);
    snprintf(file_name, sizeof file_name, "posts/%s_posts.txt", id);
    remove(file_name);
}

#endif
