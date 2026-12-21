#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    char *str = malloc(sizeof("Hello, World!\n"));
    if (!str) {
        puts("No memory for malloc!\n");
    } else {
        str[0] = 'H';
        str[1] = 'e';
        str[2] = 'l';
        str[3] = 'l';
        str[4] = 'o';
        str[5] = ',';
        str[6] = ' ';
        str[7] = 'W';
        str[8] = 'o';
        str[9] = 'r';
        str[10] = 'l';
        str[11] = 'd';
        str[12] = '!';
        str[13] = '\n';
        str[14] = 0;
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