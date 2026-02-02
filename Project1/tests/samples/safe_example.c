
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include <unistd.h>

void safe_copy(const char *src) {
    char buffer[32];

    strncpy(buffer, src, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';
}

void safe_input() {
    char name[32];
    fgets(name, sizeof(name), stdin);
}

void safe_print(const char *msg) {
    printf("%s\n", msg);
    fprintf(stderr, "%s\n", msg);
}

void safe_time() {
    time_t t = time(NULL);
    struct tm *tm_info = localtime_r(&t);
    printf("%02d:%02d\n", tm_info->tm_hour, tm_info->tm_min);
}

void safe_alloc(int count, int size) {
    if (count > SIZE_MAX / size) {
        return;
    }
    void *ptr = malloc(count * size);
    free(ptr);
}

void safe_exec() {
    char *args[] = {"/bin/ls", "-l", NULL};
    execve("/bin/ls", args, NULL);
}

int main() {
    safe_copy("hello");
    safe_input();
    safe_print("safe");
    safe_time();
    safe_alloc(10, 20);
    return 0;
}
