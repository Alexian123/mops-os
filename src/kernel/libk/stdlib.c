#include <libk/stdlib.h>

#include <status.h>

#include <libk/ctype.h>

int itoa(char *dest, int num) {
    if (!dest) return -STATUS_INVALID_ARG_ERROR;

    if (num == 0) {
        dest[0] = '0';
        dest[1] = 0;
        return STATUS_OK;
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
    return STATUS_OK;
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