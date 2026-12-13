#ifndef __VGA_TEXT_H___
#define __VGA_TEXT_H___

#define VGA_COLUMNS 80
#define VGA_ROWS    25

#include <types.h>

void vga_clearscr(void);

void vga_putc(char c);
void vga_puts(const char *str);
void vga_puti(int i);

void vga_puthb(u8 val);
void vga_puthw(u16 val);
void vga_puthdw(u32 val);
void vga_puthqw(u64 val);

#endif