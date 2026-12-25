#ifndef __VGA_TEXT_H___
#define __VGA_TEXT_H___

#define VGA_COLUMNS             80
#define VGA_ROWS                25
#define VGA_BUFF_TOTAL_SIZE     (VGA_ROWS * VGA_COLUMNS * 2)

#include <types.h>

struct vga_buffer
{
    u8 buffer[VGA_BUFF_TOTAL_SIZE];
    u8 col;
    u8 row;
};

void vga_clearscr(void);

void vga_putc(char c);
int vga_puts(const char *str);

void vga_putc_external(char c, struct vga_buffer *external_buffer);
int vga_save_buffer(struct vga_buffer *dst);
int vga_load_buffer(const struct vga_buffer *src);

#endif