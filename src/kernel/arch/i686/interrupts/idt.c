#include <arch/i686/interrupts/idt.h>
#include <arch/i686/drivers/vga_text.h>
#include <arch/i686/port_io.h>
#include <arch/i686/kernel_utils.h>
#include <arch/i686/tasks/task.h>
#include <arch/i686/interrupts/int80h.h>

#include <config.h>
#include <status.h>

#include <libk/string.h>

struct idt_entry
{
    u16 offset1;    // offset bits 0-15
    u16 selector;   // selector in GDT
    u8 unused;      // set to 0
    u8 type_attr;   // descriptor type & attribs
    u16 offset2;    // offset bits 16-31  
} ATTR_PACKED;

struct idt_desc
{
    u16 limit;
    u32 base;
} ATTR_PACKED;

static struct idt_entry idt[MAX_INTERRUPTS];
static struct idt_desc idt_descriptor;

extern void ASMCALL idt_load(struct idt_desc *idt_desc);
extern void ASMCALL int21h(void);
extern void ASMCALL no_int(void);
extern void ASMCALL int80h(void);

void ASMCALL no_int_handler(void) {
    //kernel_panic("Unmapped interrupt occured!");
    outb(0x20, 0x20);
}

void ASMCALL int21h_handler(void) {
    vga_puts("Key pressed!");
    outb(0x20, 0x20);
}

int ASMCALL int80h_handler(int cmd, struct interrupt_frame *fp) {
    kernel_resume();
    task_current_save_state(fp);
    int res = int80h_handle_command(cmd, fp);
    task_resume_current();
    return res; 
}

void idt_zero(void) {
    vga_puts("Oh no! Division by zero is not cool.\n");
    for (;;);
}

void idt_init(void) {
    memset(idt, 0, sizeof(idt));
    idt_descriptor.limit = sizeof(idt) - 1;
    idt_descriptor.base = (u32)idt;

    for (int i = 0; i < MAX_INTERRUPTS; ++i) {
        idt_set(i, no_int);
    }

    idt_set(0, idt_zero);
    idt_set(0x21, int21h);
    idt_set(0x80, int80h);

    // lidt
    idt_load(&idt_descriptor);

    // register int80h commands
    int80h_init();
}

void idt_set(int interrupt, void *addr) {
    struct idt_entry *desc = &idt[interrupt]; 
    desc->offset1 = (u32) addr & 0xFFFF;
    desc->selector = KERNEL_CODE_SELECTOR;
    desc->unused = 0;
    desc->type_attr = 0xEE;
    desc->offset2 = (u32) addr >> 16;
}