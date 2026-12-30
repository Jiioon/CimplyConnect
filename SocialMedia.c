#include "API/core.h"

void go_to_project(void) {
    FILE *f = fopen("SocialMedia.c", "r");
    if (f) fclose(f);
    else CHDIR("..");
}

int main(void) {
    srand(time(NULL));
    go_to_project();
    load_all();
    system(CLEAR);
    while (1) {
        printf("\n\t\t\tCimplyConnect\n\n");
        printf("1. Sign Up\n2. Log In\n3. Exit\n\n");
        int choice = read_int("Enter your choice: ");

        if (choice == 1) sign_up();
        else if (choice == 2) log_in();
        else if (choice == 3) break;
        else printf("Invalid choice.\n");
    }
    printf("Exiting...\n");
    return 0;
}
