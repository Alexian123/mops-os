#ifndef __LIBC32_STDLIB_H
#define __LIBC32_STDLIB_H

#include <stddef.h>

void* malloc(size_t size);
void free(void *ptr);

// converts int to string
// dest capacity must be at least 3 bytes (1 byte per digit + 1 byte for sign + null terminator)
int itoa(char *dest, int num);

int atoi(const char *str);

#endif