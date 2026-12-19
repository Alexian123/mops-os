#include <stdio.h>

int main(int argc, char **argv) {
    puts("Lu Lu Lu I have some apples, but from C!\n");
    for (;;) {
        int c = getchar();
        putchar(c);
    }
    return 0;
}