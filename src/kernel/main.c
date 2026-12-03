#include <common.h>
#include <interrupts/idt.h>
#include <port_io.h>
#include <utils.h>
#include <fs/file.h>

// memory
#include <memory/kheap.h>
#include <memory/paging.h>

// drivers
#include <drivers/vga_text.h>
#include <drivers/disk.h>

// libk
#include <libk/string.h>
#include <libk/stdlib.h>

static PAGING_4GB_CHUNK *kchunk = NULL;

void ASMCALL kmain(void) {
    vga_clearscr();
    vga_puts("Welcome to MOPS-OS!\n");

    // init kernel heap
    kheap_init();
    vga_puts("Initialized kernel heap.\n");

    // init file systems
    fs_init();
    vga_puts("Initialized file systems.\n");

    // init disks
    disk_mount(0);
    vga_puts("Located and initialized all disks (lie).\n");

    // load IDT
    idt_init();
    vga_puts("Loaded IDT.\n");

    // create kernel page dir and load it
    kchunk = paging_create_4gb_chunk(PAGING_IS_WRITEABLE | PAGING_IS_PRESENT | PAGING_ACCESS_FROM_ALL);    // should remove PAGING_ACCESS_FROM_ALL
    u32 *kernel_page_dir = paging_get_directory_from_4gb_chunk(kchunk);
    paging_switch(kernel_page_dir);
    paging_enable();
    vga_puts("Loaded kernel page directory. Paging is now active.\n");

    enable_interrupts();
    vga_puts("Interrupts are now active. Beware!\n");

    int res = 0;

    res = fs_mkdir(path_parse("0:/test"));
    vga_puts("mkdir:");
    vga_puti(res);
    vga_putc('\n');

    res = fs_touch(path_parse("0:/file.c"));
    vga_puts("touch:");
    vga_puti(res);
    vga_putc('\n');

    res = fs_mkdir(path_parse("0:/test/inner"));
    vga_puts("mkdir:");
    vga_puti(res);
    vga_putc('\n');

    res = fs_touch(path_parse("0:/test/file"));
    vga_puts("touch:");
    vga_puti(res);
    vga_putc('\n');

    res = fs_touch(path_parse("0:/test/a.txt"));
    vga_puts("touch:");
    vga_puti(res);
    vga_putc('\n');

    fd_t fd = fs_fopen(path_parse("0:/test/a.txt"), FILE_MODE_WRITE);
    vga_puts("fopen:");
    vga_puti(fd);
    vga_putc('\n');

    szt count = fs_fwrite("Hello, World!", 14, 1, fd);
    vga_puts("fwrite:");
    vga_puti((int)count);
    vga_putc('\n');

    res = fs_fclose(fd);
    vga_puts("fclose:");
    vga_puti(res);
    vga_putc('\n');

    res = fs_copy(path_parse("0:/test/"), path_parse("0:/test_copy"), 0);
    vga_puts("copy:");
    vga_puti(res);
    vga_putc('\n');

    struct filestat stat;
    res = fs_lsdir_begin(path_parse("0:/test_copy"));
    vga_puts("lsdir_begin:");
    vga_puti(res);
    vga_putc('\n');
    while ((res = fs_lsdir_next(path_parse("0:/test_copy"), &stat)) > 0) {
        vga_puts("lsdir_next:");
        vga_puti(res);
        vga_putc('\n');
        vga_puts(stat.name);
        vga_putc('\n');
    }
    vga_puts("lsdir_next:");
    vga_puti(res);
    vga_putc('\n');

    fd = fs_fopen(path_parse("0:/test/a.txt"), FILE_MODE_READ);
    vga_puts("fopen:");
    vga_puti(fd);
    vga_putc('\n');

    char buf[32];
    memset(buf, 0, 32);
    count = fs_fread(buf, 14, 1, fd);
    vga_puts("fread:");
    vga_puti((int)count);
    vga_putc('\n');

    res = fs_fclose(fd);
    vga_puts("fclose:");
    vga_puti(res);
    vga_putc('\n');

    vga_puts(buf);
    vga_putc('\n');

    // kmain is eternal
    for (;;);
}