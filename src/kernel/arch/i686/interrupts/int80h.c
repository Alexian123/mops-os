#include <arch/i686/interrupts/int80h.h>
#include <arch/i686/interrupts/idt.h>
#include <arch/i686/kernel_utils.h>
#include <arch/i686/tasks/task.h>
#include <arch/i686/drivers/vga_text.h>

#include <process/process.h>
#include <keyboard.h>
#include <config.h>
#include <status.h>
#include <types.h>

#include <libk/string.h>

static int80h_command_func_t int80h_commands[MAX_INT80H_COMMANDS];

// default int80h commands
static int _int80h_cmd0_test(struct interrupt_frame *fp);
static int _int80h_cmd1_proc_exec(struct interrupt_frame *fp);
static int _int80h_cmd2_getc(struct interrupt_frame *fp);
static int _int80h_cmd3_putc(struct interrupt_frame *fp);
static int _int80h_cmd4_malloc(struct interrupt_frame *fp);
static int _int80h_cmd5_free(struct interrupt_frame *fp);

void int80h_init(void) {
    memset(int80h_commands, 0, sizeof(int80h_commands));
    int80h_register_command(CMD0_TEST, _int80h_cmd0_test);
    int80h_register_command(CMD1_PROC_EXEC, _int80h_cmd1_proc_exec);
    int80h_register_command(CMD2_GETC, _int80h_cmd2_getc);
    int80h_register_command(CMD3_PUTC, _int80h_cmd3_putc);
    int80h_register_command(CMD4_MALLOC, _int80h_cmd4_malloc);
    int80h_register_command(CMD5_FREE, _int80h_cmd5_free);
}

int int80h_handle_command(int cmd, struct interrupt_frame *fp) {
    if (cmd < 0 || cmd >= MAX_INT80H_COMMANDS || !fp)
        return -STATUS_INVALID_ARG_ERROR;

    int80h_command_func_t command = int80h_commands[cmd];
    if (!command)
        return -STATUS_UNSUPPORTED_ERROR;

    return command(fp);
}

void int80h_register_command(int80h_cmd_id_t cmd_id, int80h_command_func_t command) {
    if (cmd_id < 0 || cmd_id >= MAX_INT80H_COMMANDS) {
        kernel_panic("Int80h command id out of bounds!");
    }
    int80h_commands[cmd_id] = command; 
}

static int _int80h_cmd0_test(struct interrupt_frame *fp) {
    return STATUS_OK;
}

static int _int80h_cmd1_proc_exec(struct interrupt_frame *fp) {
    TASK *crt = task_get_current();
    char *filename_user = task_get_stack_element(crt, 0);

    char buf[PATH_MAX_LEN];
    memset(buf, 0, sizeof(buf));
    
    int res = task_copy_str_to_kernel(crt, filename_user, buf, sizeof(buf));
    if (res != STATUS_OK) {
        return -STATUS_IO_ERROR;
    }

    PROCESS *proc = process_load(buf);
    if (IS_ERR(proc)) {
        return PTR_ERR(proc);
    }
    process_switch(proc);
    
    TASK *task = process_get_main_task(proc);
    task_switch(task);
    task_return_to_userspace(task);

    return STATUS_OK; // should not happen, trust me bro
}

static int _int80h_cmd2_getc(struct interrupt_frame *fp) {
    char c = 0;
    int res = keyboard_pop(&c);
    return res == STATUS_OK ? c : 0;
}

static int _int80h_cmd3_putc(struct interrupt_frame *fp) {
    TASK *crt = task_get_current();
    int c = (int)task_get_stack_element(crt, 0);
    vga_putc((char)c);
    if ((char)c == '\r') {
        vga_putc('\n');
    }
    return c;
}

static int _int80h_cmd4_malloc(struct interrupt_frame *fp) {
    TASK *crt = task_get_current();
    szt size = (szt)task_get_stack_element(crt, 0); 
    PROCESS *proc = task_get_process(crt);
    return (int)process_malloc(proc, size);
}

static int _int80h_cmd5_free(struct interrupt_frame *fp) {
    TASK *crt = task_get_current();
    void *ptr = task_get_stack_element(crt, 0); 
    PROCESS *proc = task_get_process(crt);
    process_free(proc, ptr);
    return STATUS_OK;   // no return code expected
}