#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TEST_STR "Hello, World from user land!\n"

int main(int argc, char **argv) {
    char *str = malloc(sizeof(TEST_STR));
    if (!str) {
        puts("No memory for malloc!\n");
    } else {
        strcpy(str, TEST_STR);
        puts(str);
    }
    free(str);

    // page fault code
    // str[0] = 'A';
    // str[1] = 'B';
    // str[2] = 0;
    // puts(str);

    puts("Lu Lu Lu I have some apples, but from C!\n");
    for (;;) {
        int c = getchar();
        putchar(c);
    }
    return 0;
}