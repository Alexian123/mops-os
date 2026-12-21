#ifndef __LIBK_STDIO_H__
#define __LIBK_STDIO_H__

#include <stdarg.h>

int printf(const char* fmt, ...);
int vprintf(const char *fmt, va_list ap);

#endif