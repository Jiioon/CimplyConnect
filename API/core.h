#ifndef CORE_H
#define CORE_H

#include "friend.h"

int valid_email(const char *s) {
    const char *at = strchr(s, '@');
    if (!at || at == s || strchr(at + 1, '@') || strchr(s, ' ')) return 0;
    const char *dot = strrchr(at, '.');
    return dot && dot > at + 1 && dot[1] != '\0';
}

int valid_password(const char *s) {
    int letter = 0, digit = 0;
    for (int i = 0; s[i]; i++) {
        if (isalpha((unsigned char)s[i])) letter = 1;
        if (isdigit((unsigned char)s[i])) digit = 1;
    }
    return strlen(s) >= 8 && letter && digit;
}

int valid_phone(const char *s) {
    int len = strlen(s);
    for (int i = 0; i < len; i++)
        if (!isdigit((unsigned char)s[i]) && !(i == 0 && s[i] == '+')) return 0;
    return len >= 10 && len <= 15;
}

unsigned long make_password(const char *id, const char *pass) {
    char buf[80];
    snprintf(buf, sizeof buf, "%s:%s", id, pass);
    return hash_text(buf);
}

void generate_unique_id(char *id) {
    const char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    do {
        for (int i = 0; i < ID_LENGTH - 1; i++) id[i] = chars[rand() % 36];
        id[ID_LENGTH - 1] = '\0';
    } while (find_user_by_id(id));
}

int ask_name(char *name) {
    char temp[LEN];
    do if (!ask("Name: ", temp, LEN)) return 0;
    while (!temp[0]);
    strcpy(name, temp);
    return 1;
}

int ask_email(char *email) {
    char temp[LEN];
    while (ask("Email: ", temp, LEN)) {
        lower(temp);
        if (!valid_email(temp)) printf("Wrong email format.\n");
        else if (find_user_by_email(temp)) printf("Email already used.\n");
        else {
            strcpy(email, temp);
            return 1;
        }
    }
    return 0;
}

int ask_password(User *u) {
    char pass[LEN];
    while (ask("Password (8+, letters and digits): ", pass, LEN)) {
        if (valid_password(pass)) {
            u->password = make_password(u->id, pass);
            return 1;
        }
        printf("Weak password.\n");
    }
    return 0;
}

int ask_phone(char *phone) {
    char temp[LEN];
    while (ask("Phone: ", temp, LEN)) {
        if (valid_phone(temp)) {
            strcpy(phone, temp);
            return 1;
        }
        printf("Enter 10 to 15 digits.\n");
    }
    return 0;
}

int ask_text(const char *msg, char *out, int size) {
    char temp[BIO_LEN];
    if (!ask(msg, temp, size)) return 0;
    snprintf(out, size, "%s", temp);
    return 1;
}

int ask_region(char *region) {
    char temp[LEN];
    do if (!ask("Region: ", temp, LEN)) return 0;
    while (!temp[0]);
    strcpy(region, temp);
    return 1;
}

void sign_up(void) {
    User *u = calloc(1, sizeof(User));
    generate_unique_id(u->id);
    printf("\nSIGN UP (0 = Main Menu)\n");
    if (!ask_name(u->name) || !ask_email(u->email) || !ask_password(u) ||
        !ask_phone(u->phone) || !ask_region(u->region)) {
        free(u);
        return;
    }
    u->next = user_list;
    user_list = u;
    hash_add(u);
    save_user(u);
    save_index();
    printf("Sign up successful!\n");
}

void profile(User *u) {
    printf("\nID: %s\nName: %s\nEmail: %s\nPhone: %s\n", u->id, u->name, u->email, u->phone);
    printf("Bio: %s\nInstitution: %s\nBirthdate: %s\nWorkplace: %s\n", u->bio, u->institution, u->birthdate, u->workplace);
    printf("Region: %s\n", u->region);
    printf("\nFriends:\n");
    print_friends(u);
    printf("\nPosts:\n");
    load_posts(u->id);
}

void open_user(User *me, User *u) {
    profile(u);
    printf("\n");
    if (u == me) {
        main_menu_key();
        return;
    }
    if (has(me->friends, u->id)) {
        printf("1. Remove Friend\n0. Main Menu\n");
        if (read_int("> ") == 1) unfriend(me, u);
    }
    else if (has(me->requests, u->id)) {
        printf("1. Accept\n2. Reject\n0. Main Menu\n");
        int c = read_int("> ");
        if (c == 1) make_friends(me, u);
        else if (c == 2) reject(me, u);
    }
    else if (has(u->requests, me->id)) {
        printf("Request already sent.\n");
        main_menu_key();
    }
    else {
        printf("1. Send Friend Request\n0. Main Menu\n");
        if (read_int("> ") == 1) send_request(me, u);
    }
}

void search_people(User *me) {
    char key[LEN];
    if (!ask("Search: ", key, LEN) || !key[0]) return;
    lower(key);
    User **list = new_list();
    int n = 0;
    for (User *u = user_list; u; u = u->next)
        if (contains(u->name, key) || contains(u->email, key) || contains(u->phone, key))
            list[n++] = u;
    if (!n) printf("No user found.\n");
    int i = pick(me, list, n);
    if (i >= 0) open_user(me, list[i]);
    free(list);
}

void browse(User *me, int friends_only) {
    User **list = new_list();
    int n = 0;
    if (friends_only) n = fill_list(list, me->friends);
    else
        for (User *u = user_list; u; u = u->next)
            if (u != me) list[n++] = u;
    printf("\n%s\n", friends_only ? "FRIENDS" : "PEOPLE");
    if (!n) printf("Nobody to show.\n");
    int i = pick(me, list, n);
    if (i >= 0) open_user(me, list[i]);
    free(list);
}

void send_from_list(User *me) {
    User **list = new_list();
    while (1) {
        int n = 0;
        for (User *u = user_list; u; u = u->next)
            if (can_suggest(me, u)) list[n++] = u;
        printf("\nSEND REQUEST\n");
        if (!n) printf("Nobody to show.\n");
        int i = pick(me, list, n);
        if (i < 0) break;
        send_request(me, list[i]);
    }
    free(list);
}

int delete_profile(User *me) {
    printf("Delete your profile?\n1. Yes\n0. Back\n");
    if (read_int("> ") != 1) return 0;

    for (User *u = user_list; u; u = u->next) {
        if (u != me && (has(u->friends, me->id) || has(u->requests, me->id))) {
            remove_node(&u->friends, me->id);
            remove_node(&u->requests, me->id);
            save_user(u);
        }
    }

    hash_remove(me);
    User **p = &user_list;
    while (*p != me) p = &(*p)->next;
    *p = me->next;
    delete_files(me->id);
    save_index();

    while (me->friends) remove_node(&me->friends, me->friends->id);
    while (me->requests) remove_node(&me->requests, me->requests->id);
    free(me);
    printf("Profile deleted.\n");
    return 1;
}

int settings(User *u) {
    while (1) {
        printf("\nSETTINGS\n1. Name\n2. Email\n3. Password\n4. Phone\n5. Bio\n6. Institution\n7. Birthdate\n8. Workplace\n9. Delete Profile\n10. Region\n0. Main Menu\n");
        int c = read_int("> ");
        int ok = 0;
        if (c == 0) return 0;
        if (c == 9) {
            if (delete_profile(u)) return 1;
            continue;
        }
        if (c == 1) ok = ask_name(u->name);
        else if (c == 2) {
            char email[LEN];
            if (ask_email(email)) {
                hash_remove(u);
                strcpy(u->email, email);
                hash_add(u);
                ok = 1;
            }
        }
        else if (c == 3) ok = ask_password(u);
        else if (c == 4) ok = ask_phone(u->phone);
        else if (c == 5) ok = ask_text("Bio: ", u->bio, BIO_LEN);
        else if (c == 6) ok = ask_text("Institution: ", u->institution, LEN);
        else if (c == 7) ok = ask_text("Birthdate: ", u->birthdate, LEN);
        else if (c == 8) ok = ask_text("Workplace: ", u->workplace, LEN);
        else if (c == 10) ok = ask_region(u->region);
        else printf("Invalid choice.\n");

        if (ok) {
            save_user(u);
            printf("Saved.\n");
        }
    }
}

void add_post(User *u) {
    char post[300];
    if (!ask("Write your post (0 = Main Menu): ", post, sizeof post)) return;
    if (post[0]) save_post(u->id, post);
    else printf("Post cannot be empty.\n");
}

void dashboard(User *me) {
    while (1) {
        printf("\n\t\t\tHOME - %s\n\n", me->name);
        printf("1. Settings\n2. Profile\n3. Add Post\n4. Search\n5. View Profiles\n");
        printf("6. Send Friend Request\n7. Friend Requests (%d)\n8. View Friends\n9. Remove Friend\n", count_nodes(me->requests));
        printf("10. Friends' Posts\n11. Suggestions\n12. My Network\n13. Log Out\n\n");
        int choice = read_int("Enter your choice: ");
        system(CLEAR);

        if (choice == 13) return;
        else if (choice == 1) {
            if (settings(me)) return;
        }
        else if (choice == 2) { profile(me); main_menu_key(); }
        else if (choice == 3) add_post(me);
        else if (choice == 4) search_people(me);
        else if (choice == 5) browse(me, 0);
        else if (choice == 6) send_from_list(me);
        else if (choice == 7) view_friend_requests(me);
        else if (choice == 8) browse(me, 1);
        else if (choice == 9) remove_friend(me);
        else if (choice == 10) { view_friends_posts(me); main_menu_key(); }
        else if (choice == 11) suggest_friends(me);
        else if (choice == 12) { view_network(me); main_menu_key(); }
        else printf("Invalid choice.\n");
        system(CLEAR);
    }
}

void log_in(void) {
    char email[LEN], pass[LEN];
    printf("\nLOG IN (0 = Main Menu)\n");
    if (!ask("Email: ", email, LEN) || !ask("Password: ", pass, LEN)) return;
    lower(email);
    User *u = find_user_by_email(email);
    system(CLEAR);
    if (u && u->password == make_password(u->id, pass)) dashboard(u);
    else printf("Invalid email or password!\n");
}

#endif
