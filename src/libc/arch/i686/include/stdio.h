#ifndef __LIBC32_STDIO_H
#define __LIBC32_STDIO_H

#include <stdarg.h>

int puts(const char *s);
void putchar(int c);
int getchar(void);

int printf(const char* fmt, ...);
int vprintf(const char *fmt, va_list ap);

#endif