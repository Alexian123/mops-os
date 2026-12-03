#include <common.h>
#include <interrupts/idt.h>
#include <port_io.h>
#include <utils.h>
#include <fs/file.h>
#include <gdt.h>
#include <tasks/tss.h>

// memory
#include <memory/kheap.h>
#include <memory/paging.h>

// drivers
#include <drivers/vga_text.h>
#include <drivers/disk.h>

// libk
#include <libk/string.h>

// tests
#include <tests/smoke_test.h>

static PAGING_4GB_CHUNK *kchunk = NULL;

void ASMCALL kmain(void) {
    vga_clearscr();
    vga_puts("Welcome to MOPS-OS!\n");

    // init gdt
    gdt_init();
    vga_puts("Initialized global descriptor table.\n");

    // init kernel heap
    kheap_init();
    vga_puts("Initialized kernel heap.\n");

    // init file systems
    fs_init();
    vga_puts("Initialized file systems.\n");

    // init disks
    disk_mount(0);
    vga_puts("Mounted disk 0 (primary disk).\n");

    // load IDT
    idt_init();
    vga_puts("Loaded interrupt descriptor table.\n");

    // init TSS
    tss_init();
    vga_puts("Initialized task state segment.\n");

    // create kernel page dir and load it
    kchunk = paging_create_4gb_chunk(PAGING_IS_WRITEABLE | PAGING_IS_PRESENT | PAGING_ACCESS_FROM_ALL);    // should remove PAGING_ACCESS_FROM_ALL
    u32 *kernel_page_dir = paging_get_directory_from_4gb_chunk(kchunk);
    paging_switch(kernel_page_dir);
    paging_enable();
    vga_puts("Loaded kernel page directory. Paging is now active.\n");

    enable_interrupts();
    vga_puts("Interrupts are now active. Beware!\n");

    //run_fs_smoke_test_primary_disk();

    // kmain is eternal
    for (;;);
}