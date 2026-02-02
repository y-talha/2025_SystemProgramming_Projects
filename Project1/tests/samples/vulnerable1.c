
#include <stdio.h>
#include <string.h>
#include <time.h>

void copy_user_input(char *src) {
    char buffer[16];
    char msg[64];

    gets(buffer);                 // UNSAFE
    strcpy(msg, buffer);          // UNSAFE
    strcat(msg, "!!!");           // UNSAFE
}

void log_message(char *user) {
    char log[128];
    sprintf(log, "User: %s", user);   // UNSAFE
    printf("%s\n", log);
}

void read_input() {
    char name[32];
    scanf("%s", name);            // UNSAFE
}

void print_time() {
    time_t t = time(NULL);
    printf("%s", ctime(&t));      // UNSAFE
}

int main() {
    char input[] = "test";
    copy_user_input(input);
    log_message(input);
    read_input();
    print_time();
    return 0;
}
