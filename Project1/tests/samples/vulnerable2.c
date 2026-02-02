
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void run(char *cmd) {
    printf(cmd);                  // FORMAT STRING
    fprintf(stderr, cmd);         // FORMAT STRING

    system(cmd);                  // COMMAND INJECTION
    popen(cmd, "r");              // COMMAND INJECTION
}

void allocate(int count, int size) {

    // UNSAFE: no SIZE_MAX check
    void *ptr1 = malloc(count * size);

    // SAFE
    if (count > SIZE_MAX / size) {
        return;
    }
    void *ptr2 = malloc(count * size);

    // UNSAFE again !!!
    void *ptr3 = malloc(count * size);
}

int main() {
    char input[] = "ls";
    run(input);
    allocate(1000, 1000);
    return 0;
}
