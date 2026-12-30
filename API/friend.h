#ifndef FRIEND_H
#define FRIEND_H

#include "read_write.h"

int count_users(void) {
    int n = 0;
    for (User *u = user_list; u; u = u->next) n++;
    return n;
}

int contains(const char *text, const char *key) {
    char copy[LEN];
    snprintf(copy, LEN, "%s", text);
    lower(copy);
    return strstr(copy, key) != NULL;
}

void make_friends(User *a, User *b) {
    add_node(&a->friends, b->id);
    add_node(&b->friends, a->id);
    remove_node(&a->requests, b->id);
    remove_node(&b->requests, a->id);
    save_user(a);
    save_user(b);
}

int mutual_count(User *a, User *b) {
    int n = 0;
    for (Node *f = a->friends; f; f = f->next)
        if (has(b->friends, f->id)) n++;
    return n;
}

int can_suggest(User *me, User *u) {
    return u != me && !has(me->friends, u->id) && !has(me->requests, u->id) && !has(u->requests, me->id);
}

int same_region(User *a, User *b) {
    char x[LEN], y[LEN];
    snprintf(x, LEN, "%s", a->region);
    snprintf(y, LEN, "%s", b->region);
    lower(x);
    lower(y);
    return x[0] && strcmp(x, y) == 0;
}

void print_user(int i, User *me, User *u) {
    printf("%d. %s", i + 1, u->name);
    if (u != me && mutual_count(me, u)) printf(" (%d mutual)", mutual_count(me, u));
    if (u->region[0]) printf(" - %s", u->region);
    printf("\n");
}

int pick(User *me, User **list, int n) {
    for (int i = 0; i < n; i++) print_user(i, me, list[i]);
    printf("0. Main Menu\n");
    while (1) {
        int c = read_int("> ");
        if (c == 0) return -1;
        if (c > 0 && c <= n) return c - 1;
        printf("Invalid choice.\n");
    }
}

User **new_list(void) {
    return malloc((count_users() + 1) * sizeof(User *));
}

int fill_list(User **list, Node *ids) {
    int n = 0;
    for (; ids && n < count_users(); ids = ids->next) {
        User *u = find_user_by_id(ids->id);
        if (u) list[n++] = u;
    }
    return n;
}

void send_request(User *me, User *other) {
    if (has(me->requests, other->id)) {
        make_friends(me, other);
        printf("You are now friends.\n");
    } else {
        add_node(&other->requests, me->id);
        save_user(other);
        printf("Request sent to %s.\n", other->name);
    }
}

void unfriend(User *me, User *other) {
    remove_node(&me->friends, other->id);
    remove_node(&other->friends, me->id);
    save_user(me);
    save_user(other);
    printf("Removed %s.\n", other->name);
}

void reject(User *me, User *other) {
    remove_node(&me->requests, other->id);
    save_user(me);
    printf("Rejected.\n");
}

void view_friend_requests(User *me) {
    User **list = new_list();
    while (1) {
        int n = fill_list(list, me->requests);
        printf("\nFRIEND REQUESTS\n");
        if (!n) printf("No requests.\n");
        int i = pick(me, list, n);
        if (i < 0) break;
        printf("\n%s\n1. Accept\n2. Reject\n0. Back\n", list[i]->name);
        int c = read_int("> ");
        if (c == 1) {
            make_friends(me, list[i]);
            printf("You are now friends.\n");
        }
        else if (c == 2) reject(me, list[i]);
    }
    free(list);
}

void remove_friend(User *me) {
    User **list = new_list();
    while (1) {
        int n = fill_list(list, me->friends);
        printf("\nREMOVE FRIEND\n");
        if (!n) printf("No friends yet.\n");
        int i = pick(me, list, n);
        if (i < 0) break;
        printf("\nRemove %s?\n1. Yes\n0. Back\n", list[i]->name);
        if (read_int("> ") == 1) unfriend(me, list[i]);
    }
    free(list);
}

void print_friends(User *u) {
    if (!u->friends) printf("No friends yet.\n");
    for (Node *n = u->friends; n; n = n->next) {
        User *f = find_user_by_id(n->id);
        if (f) printf("- %s\n", f->name);
    }
}

void view_friends_posts(User *me) {
    if (!me->friends) printf("No friends yet.\n");
    for (Node *n = me->friends; n; n = n->next) {
        User *f = find_user_by_id(n->id);
        if (!f) continue;
        printf("\n%s\n", f->name);
        load_posts(f->id);
    }
}

void suggest_friends(User *me) {
    int total = count_users(), front = 0, rear = 0, m = 0, r = 0;
    User **queue = new_list(), **list = new_list(), **nearby = new_list();
    for (User *u = user_list; u; u = u->next) u->level = -1;

    me->level = 0;
    queue[rear++] = me;
    while (front < rear && rear <= total) {
        User *cur = queue[front++];
        if (cur->level == 2) continue;
        for (Node *n = cur->friends; n; n = n->next) {
            User *f = find_user_by_id(n->id);
            if (!f || f->level != -1) continue;
            f->level = cur->level + 1;
            queue[rear++] = f;
        }
    }

    for (User *u = user_list; u; u = u->next) {
        if (!can_suggest(me, u)) continue;
        if (u->level == 2) {
            int i = m++;
            while (i > 0 && mutual_count(me, list[i - 1]) < mutual_count(me, u)) {
                list[i] = list[i - 1];
                i--;
            }
            list[i] = u;
        }
        else if (same_region(me, u)) nearby[r++] = u;
    }

    for (int i = 0; i < r && i < 5; i++) {
        int j = i + rand() % (r - i);
        User *t = nearby[i];
        nearby[i] = nearby[j];
        nearby[j] = t;
        list[m++] = nearby[i];
    }

    while (1) {
        printf("\nSUGGESTIONS - type a number to send request\n");
        if (!m) printf("No suggestions.\n");
        int i = pick(me, list, m);
        if (i < 0) break;
        send_request(me, list[i]);
        for (m--; i < m; i++) list[i] = list[i + 1];
    }
    free(queue);
    free(list);
    free(nearby);
}

void dfs(User *u) {
    u->level = 1;
    printf("%s  %s\n", u->id, u->name);
    for (Node *n = u->friends; n; n = n->next) {
        User *f = find_user_by_id(n->id);
        if (f && !f->level) dfs(f);
    }
}

void view_network(User *me) {
    for (User *u = user_list; u; u = u->next) u->level = 0;
    dfs(me);
}

#endif
