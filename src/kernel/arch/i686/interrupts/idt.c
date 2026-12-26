#include <arch/i686/interrupts/idt.h>
#include <arch/i686/drivers/vga_text.h>
#include <arch/i686/port_io.h>
#include <arch/i686/kernel_utils.h>
#include <arch/i686/tasks/task.h>
#include <arch/i686/interrupts/int80h.h>

#include <process/process.h>
#include <config.h>
#include <status.h>

#include <libk/string.h>

static const char *const exceptions[CPU_EXCEPTIONS] = {
    "Divide by zero error",
    "Debug",
    "Non-maskable Interrupt",
    "Breakpoint",
    "Overflow",
    "Bound Range Exceeded",
    "Invalid Opcode",
    "Device Not Available",
    "Double Fault",
    "Coprocessor Segment Overrun",
    "Invalid TSS",
    "Segment Not Present",
    "Stack-Segment Fault",
    "General Protection Fault",
    "Page Fault",
    "Unknown",
    "x87 Floating-Point Exception",
    "Alignment Check",
    "Machine Check",
    "SIMD Floating-Point Exception",
    "Virtualization Exception",
    "Control Protection Exception ",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "Hypervisor Injection Exception",
    "VMM Communication Exception",
    "Security Exception",
    "Unknown"
};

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

static interrupt_callback_func_t callbacks[MAX_INTERRUPTS];
extern void *isr_ptr_table[MAX_INTERRUPTS];

extern void ASMCALL idt_load(struct idt_desc *idt_desc);
extern void ASMCALL int80h_wrapper(void);

static void _idt_set(int interrupt, void *addr) {
    if (interrupt < 0 || interrupt >= MAX_INTERRUPTS) {
        kernel_panic("Interrupt number out of bounds!");
    }
    struct idt_entry *desc = &idt[interrupt]; 
    if (desc) {
        desc->offset1 = (u32) addr & 0xFFFF;
        desc->selector = KERNEL_CODE_SELECTOR;
        desc->unused = 0;
        desc->type_attr = 0xEE;
        desc->offset2 = (u32) addr >> 16;
    }
}

static void _idt_exception_callback(struct interrupt_frame *fp, int interrupt) {
    TASK *crt = task_get_current();
    PROCESS *proc = task_get_process(crt);
    pid_t pid = process_get_pid(proc);
    PROCESS *parent = process_get_parent(proc);
    
    // notify parent of termination with exception
    process_set_child_state(parent, pid, CHILD_STATE_EXCEPTION);
    process_set_child_exit_code(parent, pid, interrupt); // ret code will be exception number (>0)

    // kill process
    process_terminate(proc);

    // run something else
    task_run_next();
}

static void _idt_irq0_callback(struct interrupt_frame *fp, int interrupt) {
    outb(0x20, 0x20);
    task_run_next();
}

void ASMCALL general_interrupt_handler(int interrupt, struct interrupt_frame *fp) {
    kernel_resume();

    if (interrupt < 0 || interrupt >= MAX_INTERRUPTS) {
        kernel_panic("Interrupt number out of bounds!");
    }

    interrupt_callback_func_t callback = callbacks[interrupt];
    if (callback) {
        task_current_save_state(fp);
        callback(fp, interrupt);
    } else if (interrupt < CPU_EXCEPTIONS) {
        // default exception behaviour
        kernel_panic("Unhandled CPU Exception: %s (%d)", exceptions[interrupt], interrupt);
    }

    task_resume_current();
    outb(0x20, 0x20);
}

int ASMCALL int80h_handler(int cmd, struct interrupt_frame *fp) {
    kernel_resume();
    task_current_save_state(fp);
    int res = int80h_handle_command(cmd, fp);
    task_resume_current();
    return res; 
}

void idt_init(void) {
    memset(idt, 0, sizeof(idt));
    idt_descriptor.limit = sizeof(idt) - 1;
    idt_descriptor.base = (u32)idt;

    for (int i = 0; i < MAX_INTERRUPTS; ++i) {
        _idt_set(i, isr_ptr_table[i]);
    }

    // overwrite int80h
    _idt_set(0x80, int80h_wrapper);

    // lidt
    idt_load(&idt_descriptor);

    // register exception callback
    for (int i = 0; i < CPU_EXCEPTIONS; ++i) {
        idt_set_callback(i, _idt_exception_callback);
    }

    // register timer irq callback
    idt_set_callback(IRQ_START_INDEX, _idt_irq0_callback);

    // register int80h commands
    int80h_init();
}

void idt_set_callback(int interrupt, interrupt_callback_func_t callback) {
    if (interrupt < 0 || interrupt >= MAX_INTERRUPTS) {
        kernel_panic("Interrupt number out of bounds!");
    }
    callbacks[interrupt] = callback;
}