#include <common.h>
#include <interrupts/idt.h>
#include <port_io.h>
#include <utils.h>
#include <fs/file.h>
#include <gdt.h>

// tasks & processes
#include <tasks/tss.h>
#include <tasks/task.h>
#include <tasks/process.h>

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

static PAGING_4GB_DIR *kernel_page_dir = NULL;

extern void ASMCALL set_kernel_segment_regs(void);

void kernel_resume(void) {
    set_kernel_segment_regs();
    paging_switch(kernel_page_dir);
}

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
    kernel_page_dir = paging_create_4gb_dir(PAGING_IS_WRITEABLE | PAGING_IS_PRESENT | PAGING_ACCESS_FROM_ALL);    // should remove PAGING_ACCESS_FROM_ALL
    paging_switch(kernel_page_dir);
    paging_enable();
    vga_puts("Loaded kernel page directory. Paging is now active.\n");

    // enable_interrupts();
    // vga_puts("Interrupts are now active. Beware!\n");

    //run_fs_smoke_test_primary_disk();

    PROCESS *proc = process_load("0:/blank.bin");
    if (IS_ERR_OR_NULL(proc)) {
        panic("Failed to load process!");
    }

    task_run_big_bang();

    // kmain is eternal
    for (;;);
}