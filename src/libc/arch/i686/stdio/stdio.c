#include <stdio.h>

extern void _puts(const char *s);
extern void _putchar(int c);
extern int _getchar(void);

void puts(const char *s) {
    if (!s) return;
    _puts(s);
}

void putchar(int c) {
    if (c == 0) return;
    _putchar(c);
}

int getchar(void) {
    return _getchar();
}