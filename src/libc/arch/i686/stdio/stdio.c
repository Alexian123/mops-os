#include <stdio.h>
#include <stddef.h>

enum printf_state
{
    PRINTF_STATE_DEFAULT,
    PRINTF_STATE_FORMAT_SPEC
};

extern int _putchar(int c);
extern int _getchar(void);

static int _print_unsigned(unsigned int number, int radix);
static int _print_signed(int number, int radix);

static const char HEX_CHARS[] = "0123456789abcdef";

int putchar(int c) {
    if (c == 0) return 0;
    return _putchar(c);
}

int getchar(void) {
    return _getchar();
}

int puts(const char *s) {
    if (!s) return 0;
    int bytes = 0;
    while (*s) {
        putchar(*s);
        ++s;
        ++bytes;
    }
    return bytes;
}

char* gets(char *s, int size) {
    if (!s)
        return NULL;
    if (size <= 0)
        return s;

    int i = 0;
    while (i < size - 1) {
        int c = getchar();

        if (c == '\n' || c == '\r')
            break;

        if (c == '\b') {
            if (i > 0) {
                --i;
                s[i] = '\0';
                putchar('\b');
            }
            continue;
        }

        s[i++] = (char)c;
        putchar(c);
    }

    s[i] = '\0';
    return s;
}

int printf(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int bytes = vprintf(fmt, ap);
    va_end(ap);
    return bytes;
}

int vprintf(const char *fmt, va_list ap) {
    int bytes = 0;
    enum printf_state state = PRINTF_STATE_DEFAULT;
    while (*fmt) {
        switch (state) {
        case PRINTF_STATE_DEFAULT:
            if (*fmt == '%') {
                state = PRINTF_STATE_FORMAT_SPEC;
            } else {
                putchar(*fmt);
                ++bytes;
            }
            break;

        case PRINTF_STATE_FORMAT_SPEC:
            switch (*fmt) {
            case '%':
                putchar('%');
                ++bytes;
                break;

            case 'c':
                putchar(va_arg(ap, int));
                ++bytes;
                break;

            case 's':
                bytes += puts(va_arg(ap, const char*));
                break;
            
            case 'd':
                bytes += _print_signed(va_arg(ap, int), 10);
                break;

            case 'u':
                bytes += _print_unsigned(va_arg(ap, unsigned int), 10);
                break;

            case 'x':
                bytes += _print_unsigned(va_arg(ap, unsigned int), 16);
                break;

            default:    // invalid specifier
                break;
            }
            state = PRINTF_STATE_DEFAULT;
            break;

        default:
            break;
        }
        ++fmt;
    }
    return bytes;
}

static int _print_unsigned(unsigned int number, int radix) {
    int count = 0;
    char buffer[32];
    int pos = 0;

    // convert number to ASCII
    do {
        unsigned long long rem = number % radix;
        number /= radix;
        buffer[pos++] = HEX_CHARS[rem];
    } while (number > 0);

    // print number in reverse order
    while (--pos >= 0) {
        putchar(buffer[pos]);
        ++count;
    }

    return count;
}

static int _print_signed(int number, int radix) {
    int count = 0;
    if (number < 0) {
        putchar('-');
        ++count;
        count += _print_unsigned(-number, radix);
    } else {
        count += _print_unsigned(number, radix);
    }
    return count;
}