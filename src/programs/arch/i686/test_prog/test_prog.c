#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define TEST_STR "Hello, World from user land!\n"

int main(int argc, char **argv) {
    char *str = malloc(sizeof(TEST_STR));
    if (!str) {
        printf("No memory for malloc!\n");
    } else {
        strcpy(str, TEST_STR);
        printf("Allocated %d bytes at address 0x%x: %s", (int)sizeof(TEST_STR), (uint32_t)str, str);
    }
    free(str);
    
    printf("Lu Lu Lu I have some apples, but from C!\n");
    for (;;) {
        int c = getchar();
        putchar(c);
    }
    return 0;
}