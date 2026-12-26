// arch specific headers
#include <arch/i686/common.h>
#include <arch/i686/kernel_utils.h>
#include <arch/i686/gdt.h>
#include <arch/i686/paging.h>
#include <arch/i686/drivers/vga_text.h>
#include <arch/i686/drivers/disk.h>
#include <arch/i686/interrupts/idt.h>
#include <arch/i686/tasks/tss.h>
#include <arch/i686/tasks/task.h>

// internal kernel headers 
#include <fs/file.h>
#include <process/process.h>
#include <memory/kheap.h>
#include <keyboard.h>
#include <status.h>

// libk
#include <libk/string.h>
#include <libk/stdio.h>

// tests
#include <tests/smoke_test.h>

static PAGING_4GB_DIR *kernel_page_dir = NULL;

extern void ASMCALL set_kernel_segment_regs(void);

void kernel_panic(const char *fmt, ...) {
    printf("KERNEL PANIC!\n");
    va_list ap;
    va_start(ap, fmt);
    vprintf(fmt, ap);
    kernel_hang();
    va_end(ap); // unreachable I hope
}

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

    // kernel_enable_interrupts();
    // vga_puts("Interrupts are now active. Beware!\n");

    // run_fs_smoke_test_primary_disk();

    // init keyboard drivers
    keyboard_init();

    PROCESS *proc = process_load("0:/bobinit.elf", NULL);
    if (IS_ERR_OR_NULL(proc)) {
        kernel_panic("Failed to load init process!");
    }

    char **argv = process_malloc(proc, sizeof(char*) * 2);
    argv[0] = process_malloc(proc, MAX_PROCESS_ARG_LEN);
    strcpy(argv[0], "bobinit.elf");
    process_set_args(proc, 1, argv);
    process_switch(proc);

    task_run_big_bang();

    // kmain is eternal
    for (;;);
}