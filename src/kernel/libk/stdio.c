#include <libk/stdio.h>

#include <arch/i686/drivers/vga_text.h>

static const char HEX_CHARS[] = "0123456789abcdef";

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
        vga_putc(buffer[pos]);
        ++count;
    }

    return count;
}

static int _print_signed(int number, int radix) {
    int count = 0;
    if (number < 0) {
        vga_putc('-');
        ++count;
        count += _print_unsigned(-number, radix);
    } else {
        count += _print_unsigned(number, radix);
    }
    return count;
}

enum printf_state
{
    PRINTF_STATE_DEFAULT,
    PRINTF_STATE_FORMAT_SPEC
};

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
                vga_putc(*fmt);
                ++bytes;
            }
            break;

        case PRINTF_STATE_FORMAT_SPEC:
            switch (*fmt) {
            case '%':
                vga_putc('%');
                ++bytes;
                break;

            case 'c':
                vga_putc(va_arg(ap, int));
                ++bytes;
                break;

            case 's':
                bytes += vga_puts(va_arg(ap, const char*));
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