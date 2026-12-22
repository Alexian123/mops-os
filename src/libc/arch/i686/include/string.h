#ifndef __LIBC32_STRING_H
#define __LIBC32_STRING_H

#include <stddef.h>

void* memcpy(void *dst, const void *src, size_t n);
void* memset(void *s, int c, size_t n);
int memcmp(const void *lhs, const void *rhs, size_t n);

size_t strlen(const char *s);
size_t strnlen(const char *s, size_t n);
size_t strnlent(const char *s, size_t n, char t); // check an extra terminator, on top of '\0'

char* strcat(char *dst, const char *src);
char* strncat(char *dst, const char *src, size_t n);

char* strcpy(char *dst, const char *src);
char* strncpy(char *dst, const char *src, size_t n);

int strcmp(const char *dst, const char *src);
int stricmp(const char *dst, const char *src); // case-insensitive strcmp
int strncmp(const char *dst, const char *src, size_t n);
int strnicmp(const char *dst, const char *src, size_t n); // case-insensitive strncmp

int streq(const char *dst, const char *src); // checks equality, strcmp wrapper
int strieq(const char *dst, const char *src); // case-insensitive streq
int strneq(const char *dst, const char *src, size_t n); // checks equality, strncmp wrapper
int strnieq(const char *dst, const char *src, size_t n); // case-insensitive strneq

char* strchr(const char *s, char c);
char* strnchr(const char *s, char c, size_t n); // checks the first n bytes

char* strrchr(const char *s, char c); // reverse strchr
char* strnrchr(const char *s, char c, size_t n); // reverse strnchr

char* strstr(const char *s1, const char *s2);
char* strnstr(const char *s1, const char *s2, size_t n); // checks the first n bytes

char* strrstr(const char *s1, const char *s2); // reverse strstr
char* strnrstr(const char *s1, const char *s2, size_t n); // reverse strnstr

char *strtok(char *str, const char *delim);

#endif