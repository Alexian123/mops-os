#include <stdlib.h>
#include <stdint.h>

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

char* itoa(int num) {
    char *dest = malloc(12); // sign + max 10 digits + null terminator
    if (!dest) return NULL;

    if (num == 0) {
        dest[0] = '0';
        dest[1] = 0;
        return dest;
    }

    char *ptr = dest;
    int save_num = num;
    if (num < 0) {
        ptr[0] = '-';
        ++ptr;
        if (num == INT32_MIN) {
            ++num;
        }
        num *= (-1);
    }

    int tmp = num;
    int digits = 0;
    while (tmp) {
        ++digits;
        tmp /= 10;
    }

    for (int i = digits - 1; i >= 0; --i) {
        ptr[i] = DIGIT_NUM_TO_CHAR(num % 10);
        num /= 10;
    }

    if (save_num == INT32_MIN) {
        ptr[digits - 1] += 1;
    }

    ptr[digits] = 0;
    return dest;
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