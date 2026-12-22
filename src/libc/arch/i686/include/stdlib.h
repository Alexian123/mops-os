#ifndef __LIBC32_STDLIB_H
#define __LIBC32_STDLIB_H

#include <stddef.h>

void* malloc(size_t size);
void free(void *ptr);

// converts int to heap allocated string
char* itoa(int num);

int atoi(const char *str);

#endif