#include <arch/i686/drivers/vga_text.h>
#include <arch/i686/common.h>

#include <status.h>

#include <libk/string.h>
#include <libk/stdlib.h>
#include <libk/ctype.h>

static volatile u8* const vga = (volatile u8*)VGA_ADDRESS;

static u8 color = 0x0F;
static u8 tab_size = 4;
static u8 col = 0;
static u8 row = 0;

static const char HEX[] = "0123456789ABCDEF";

static void _vga_putc_at(char c, u8 row, u8 col) {
    szt index = (row * VGA_COLUMNS + col) * 2;
    vga[index] = (unsigned char)c;
    vga[index + 1] = color;
}

static void _vga_scroll(void){
    for (szt i = 1; i< VGA_ROWS; ++i) {
        for (szt j = 0; j < VGA_COLUMNS; ++j) {
            szt src = (i * VGA_COLUMNS + j) * 2;
            szt dst = ((i - 1) * VGA_COLUMNS + j) * 2;
            vga[dst] = vga[src];
            vga[dst + 1] = vga[src + 1];
        }
    }

    for (szt i = 0; i < VGA_COLUMNS; ++i) {
        szt index = ((VGA_ROWS - 1) * VGA_COLUMNS + i) * 2;
        vga[index] = ' ';
        vga[index + 1] = color;
    }
}

static void _vga_puth(u64 val, int nibbles) {
    vga_puts("0x");
    for (int i = 0; i < nibbles; ++i) {
        vga_putc(toupper((char)HEX[(val >> 4*i) & 0xF]));
        val >>= 4;
    }
}

static void _vga_backspace(void) {
    if (row == 0 && col == 0)
        return;

    if (col == 0) {
        --row;
        col = VGA_COLUMNS;
    }

    --col;
    _vga_putc_at(' ', row, col);
}

void vga_clearscr(void) {
    for (szt i = 0; i < VGA_COLUMNS * VGA_ROWS; ++i) {
        vga[i*2] = ' ';
        vga[i*2 + 1] = color;
    }
    row = 0;
    col = 0;
}

void vga_putc(char c) {
    if (c == '\n') {
        col = 0;
        ++row;
    } else if (c == '\r') {
        col = 0;
    } else if (c == '\t') {
        int spaces = tab_size - (col % tab_size);
        while (spaces-- > 0) {
            vga_putc(' ');
        }
    } else if (c == 0x08) { // backspace
        _vga_backspace();
    } else {
        _vga_putc_at(c, row, col);
        ++col;
        if (col >= VGA_COLUMNS) {
            col = 0;
            ++row;
        }
    }

    if (row >= VGA_ROWS) {
        _vga_scroll();
        row = VGA_ROWS - 1;
    }
}

void vga_puts(const char *str) {
    while (*str) {
        vga_putc(*str);
        ++str;
    }
}

void vga_puti(int i) {
    char buf[16];
    memset(buf, 0, sizeof(buf));
    if (itoa(buf, i) == STATUS_OK) {
        vga_puts(buf);
    }
}

void vga_puthb(u8 val) {
    _vga_puth((u64)val, 2);
}

void vga_puthw(u16 val) {
    _vga_puth((u64)val, 4);
}

void vga_puthdw(u32 val) {
    _vga_puth((u64)val, 8);
}

void vga_puthqw(u64 val) {
    _vga_puth((u64)val, 16);
}