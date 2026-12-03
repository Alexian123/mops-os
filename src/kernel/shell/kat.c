#include <shell/kshell.h>
#include <libk/string.h>
#include <fs/file.h>
#include <drivers/vga_text.h>

#define CAT_BUFF_BYTES 512

static char cat_buff[CAT_BUFF_BYTES + 1];

int kat(PATH *file) {
    if (!file) return -1;

    struct filestat stat;
    int res = fs_fstat(file, &stat);
    if (res != 0) {
        return -2;
    }
    
    if (stat.type != FILE_TYPE_REGULAR) {
        return -3; // cannot 'cat' a dir
    }

    fd_t fd = fs_fopen(file, FILE_MODE_READ);
    if (fd <= 0) {
        return -4;
    }

    size_t remaining = stat.size;
    while (remaining > 0) {
        memset(cat_buff, 0, CAT_BUFF_BYTES + 1);
        size_t bytes_to_read = remaining >= CAT_BUFF_BYTES ? CAT_BUFF_BYTES : remaining;
        res = fs_fread(cat_buff, bytes_to_read, 1, fd);
        if ((size_t)res != 1) {
            return -5;
        }
        remaining -= bytes_to_read;
        vga_puts(cat_buff);
    }
    vga_putc('\n');

    return fs_fclose(fd);
}