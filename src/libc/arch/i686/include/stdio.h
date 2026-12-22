#ifndef __LIBC32_STDIO_H
#define __LIBC32_STDIO_H

#include <stdarg.h>

int putchar(int c);
int getchar(void);

int puts(const char *s);
char* gets(char *s, int size);

int printf(const char* fmt, ...);
int vprintf(const char *fmt, va_list ap);

#endif