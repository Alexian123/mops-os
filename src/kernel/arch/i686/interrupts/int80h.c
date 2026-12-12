#include <arch/i686/interrupts/int80h.h>
#include <arch/i686/interrupts/idt.h>
#include <arch/i686/kernel_utils.h>
#include <arch/i686/tasks/task.h>
#include <arch/i686/drivers/vga_text.h>

#include <config.h>
#include <status.h>

#include <libk/string.h>

typedef int (*int80h_command_func_t)(struct interrupt_frame *fp);

static int80h_command_func_t int80h_commands[MAX_INT80H_COMMANDS];

static void _int80h_register_command(int cmd_id, int80h_command_func_t command);

// int80h commands
static int _int80h_cmd0_test(struct interrupt_frame *fp);
static int _int80h_cmd1_puts(struct interrupt_frame *fp);

void int80h_init(void) {
    memset(int80h_commands, 0, sizeof(int80h_commands));
    _int80h_register_command(CMD0_TEST, _int80h_cmd0_test);
    _int80h_register_command(CMD1_PUTS, _int80h_cmd1_puts);
}

int int80h_handle_command(int cmd, struct interrupt_frame *fp) {
    if (cmd < 0 || cmd >= MAX_INT80H_COMMANDS || !fp)
        return -STATUS_INVALID_ARG_ERROR;

    int80h_command_func_t command = int80h_commands[cmd];
    if (!command)
        return -STATUS_UNSUPPORTED_ERROR;

    return command(fp);
}

static void _int80h_register_command(int cmd_id, int80h_command_func_t command) {
    if (cmd_id < 0 || cmd_id >= MAX_INT80H_COMMANDS) {
        kernel_panic("Int80h command id out of bounds!");
    }
    int80h_commands[cmd_id] = command; 
}

static int _int80h_cmd0_test(struct interrupt_frame *fp) {
    return 0;
}

static int _int80h_cmd1_puts(struct interrupt_frame *fp) {
    TASK *crt = task_get_current();
    char *task_str = task_get_stack_element(crt, 0);
    char buf[PAGING_PAGE_SIZE];
    memset(buf, 0, sizeof(buf));
    int res = task_copy_str_to_kernel(crt, task_str, buf, sizeof(buf));
    if (res == STATUS_OK) {
        vga_puts(buf);
    }
    return res;
}