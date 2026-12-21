#include <stdlib.h>

#define DIGIT_CHAR_TO_NUM(c)    ((c) - '0')
#define DIGIT_NUM_TO_CHAR(n)    ((n) + '0')

extern void* _malloc(size_t size);
extern void _free(void *ptr);

void* malloc(size_t size) {
    return _malloc(size);
}

void free(void *ptr) {
    if (!ptr) return;
    _free(ptr);
}

int itoa(char *dest, int num) {
    if (!dest) return -1;

    if (num == 0) {
        dest[0] = '0';
        dest[1] = 0;
        return 0;
    }

    if (num < 0) {
        dest[0] = '-';
        ++dest;
        num *= -1;
    }

    int tmp = num;
    int digits = 0;
    while (tmp) {
        ++digits;
        tmp /= 10;
    }

    for (int i = digits - 1; i >= 0; --i) {
        dest[i] = DIGIT_NUM_TO_CHAR(num % 10);
        num /= 10;
    }

    dest[digits] = 0;
    return 0;
}

int atoi(const char *str) {
    if (!str) return 0;

    int result = 0;
    int sign = 1;

    // Skip whitespace
    while (*str == ' ' || (*str >= '\t' && *str <= '\r'))
        str++;

    // Parse sign
    if (*str == '-') {
        sign = -1;
        str++;
    } else if (*str == '+') {
        str++;
    }

    // Parse digits
    while (*str >= '0' && *str <= '9') {
        result = result * 10 + (*str - '0');
        str++;
    }

    return result * sign;
}