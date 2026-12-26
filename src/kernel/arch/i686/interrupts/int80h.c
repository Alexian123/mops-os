#include <arch/i686/interrupts/int80h.h>
#include <arch/i686/interrupts/idt.h>
#include <arch/i686/kernel_utils.h>
#include <arch/i686/tasks/task.h>

#include <memory/kheap.h>
#include <process/process.h>
#include <keyboard.h>
#include <config.h>
#include <status.h>
#include <types.h>

#include <libk/string.h>

#define SIG_NONE    0
#define SIG_KILL    1 

static int80h_command_func_t int80h_commands[MAX_INT80H_COMMANDS];

// default int80h commands
static int _int80h_cmd0_proc_exit(struct interrupt_frame *fp);
static int _int80h_cmd1_proc_exec(struct interrupt_frame *fp);
static int _int80h_cmd2_proc_get_args(struct interrupt_frame *fp);
static int _int80h_cmd3_getc(struct interrupt_frame *fp);
static int _int80h_cmd4_putc(struct interrupt_frame *fp);
static int _int80h_cmd5_malloc(struct interrupt_frame *fp);
static int _int80h_cmd6_free(struct interrupt_frame *fp);
static int _int80h_cmd7_proc_query_child(struct interrupt_frame *fp);
static int _int80h_cmd8_unused(struct interrupt_frame *fp);
static int _int80h_cmd9_proc_list(struct interrupt_frame *fp);
static int _int80h_cmd10_proc_get_name(struct interrupt_frame *fp);
static int _int80h_cmd11_proc_signal(struct interrupt_frame *fp);
static int _int80h_cmd12_proc_get_self_pid(struct interrupt_frame *fp);
static int _int80h_cmd13_proc_bring_to_front(struct interrupt_frame *fp);

void int80h_init(void) {
    memset(int80h_commands, 0, sizeof(int80h_commands));
    int80h_register_command(CMD0_PROC_EXIT, _int80h_cmd0_proc_exit);
    int80h_register_command(CMD1_PROC_EXEC, _int80h_cmd1_proc_exec);
    int80h_register_command(CMD2_PROC_GET_ARGS, _int80h_cmd2_proc_get_args);
    int80h_register_command(CMD3_GETC, _int80h_cmd3_getc);
    int80h_register_command(CMD4_PUTC, _int80h_cmd4_putc);
    int80h_register_command(CMD5_MALLOC, _int80h_cmd5_malloc);
    int80h_register_command(CMD6_FREE, _int80h_cmd6_free);
    int80h_register_command(CMD7_PROC_QUERY_CHILD, _int80h_cmd7_proc_query_child);
    int80h_register_command(CMD8_UNUSED, _int80h_cmd8_unused);
    int80h_register_command(CMD9_PROC_LIST, _int80h_cmd9_proc_list);
    int80h_register_command(CMD10_PROC_GET_NAME, _int80h_cmd10_proc_get_name);
    int80h_register_command(CMD11_PROC_SIGNAL, _int80h_cmd11_proc_signal);
    int80h_register_command(CMD12_PROC_GET_SELF_PID, _int80h_cmd12_proc_get_self_pid);
    int80h_register_command(CMD13_PROC_BRING_TO_FRONT, _int80h_cmd13_proc_bring_to_front);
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

static int _int80h_cmd0_proc_exit(struct interrupt_frame *fp) {
    TASK *crt = task_get_current();
    PROCESS *proc = task_get_process(crt);
    pid_t pid = process_get_pid(proc);
    if (pid == 0)
        return -STATUS_FORBIDDEN; // YOU'RE DONE WHEN I SAY YOU'RE DONE!

    PROCESS *parent = process_get_parent(proc);
    int code = (int)task_get_stack_element(crt, 0);

    // notify parent of termination
    process_set_child_state(parent, pid, CHILD_STATE_TERMINATED);
    process_set_child_exit_code(parent, pid, code);

    // kill process
    process_terminate(proc);

    // continue with another task
    task_run_next();

    return STATUS_OK; // should not reach this
}

static int _int80h_cmd1_proc_exec(struct interrupt_frame *fp) {
    TASK *crt = task_get_current();
    char *filename_user = task_get_stack_element(crt, 0);
    int argc = (int)task_get_stack_element(crt, 1);
    void* argv_user = task_get_stack_element(crt, 2);

    if (argc < 1)
        return -STATUS_INVALID_ARG_ERROR;

    char buf[PATH_MAX_LEN];
    memset(buf, 0, sizeof(buf));
    
    int res = task_copy_str_to_kernel(crt, filename_user, buf, sizeof(buf));
    if (res != STATUS_OK)
        return -STATUS_IO_ERROR;

    // copy pointer array from user
    szt argv_size = ((szt)argc + 1) * sizeof(char*);
    char **argv_user_ptrs = kzalloc(argv_size);
    if (!argv_user_ptrs)
        return -STATUS_NO_MEMORY_ERROR;
    res = task_copy_bytes_to_kernel(crt, argv_user, argv_user_ptrs, (int)argv_size);
    if (res != STATUS_OK) {
        kfree(argv_user_ptrs);
        return -STATUS_IO_ERROR;
    }

    PROCESS *parent = task_get_process(crt);
    PROCESS *proc = process_load(buf, parent);
    pid_t pid = process_get_pid(proc);
    if (IS_ERR(proc) || pid <= 0) {
        kfree(argv_user_ptrs);
        return PTR_ERR(proc);
    }

    // copy each arg string individually
    char **argv = process_malloc(proc, argv_size);
    if (!argv) {
        kfree(argv_user_ptrs);
        return -STATUS_NO_MEMORY_ERROR;
    }

    char arg_buf[MAX_PROCESS_ARG_LEN];
    int i;
    for (i = 0; i < argc; ++i) {
        argv[i] = process_malloc(proc, MAX_PROCESS_ARG_LEN);
        if (!argv[i]) {
            res = -STATUS_NO_MEMORY_ERROR;
            goto argv_copy_error;
        }

        memset(arg_buf, 0, sizeof(arg_buf));
        res = task_copy_str_to_kernel(crt, argv_user_ptrs[i], arg_buf, sizeof(arg_buf));
        if (res != STATUS_OK) {
            process_free(proc, argv[i]);
            res = -STATUS_NO_MEMORY_ERROR;
            goto argv_copy_error;
        }
        strncpy(argv[i], arg_buf, sizeof(arg_buf)); 
    }
    kfree(argv_user_ptrs); // no longer needed
    process_set_args(proc, argc, argv);

    // notify parent that child is running
    process_set_child_state(parent, pid, CHILD_STATE_RUNNING);

    // TASK *task = process_get_main_task(proc);
    // task_switch(task);
    // task_return_to_userspace(task);

    return (int)pid;

argv_copy_error:
    for (int j = 0; j < i; ++j)
        process_free(proc, argv[j]);
    process_free(proc, argv);
    kfree(argv_user_ptrs);
    return -STATUS_NO_MEMORY_ERROR;
}

static int _int80h_cmd2_proc_get_args(struct interrupt_frame *fp) {
    TASK *crt = task_get_current();
    PROCESS *proc = task_get_process(crt);
    int argc = process_get_argc(proc);
    void *argv_user = task_get_stack_element(crt, 0);
    char ***argv_user_phys = (char***)task_resolve_virtual_address(crt, argv_user);
    char **argv = process_get_argv(proc);
    *argv_user_phys = argv;
    return argc;
}

static int _int80h_cmd3_getc(struct interrupt_frame *fp) {
    char c = 0;
    int res = keyboard_pop(&c);
    return res == STATUS_OK ? (int)c : 0;
}

static int _int80h_cmd4_putc(struct interrupt_frame *fp) {
    TASK *crt = task_get_current();
    int c = (int)task_get_stack_element(crt, 0);
    PROCESS *proc = task_get_process(crt);
    process_putc(proc, (char)c);
    if ((char)c == '\r') {
        process_putc(proc, '\n');
    }
    return c;
}

static int _int80h_cmd5_malloc(struct interrupt_frame *fp) {
    TASK *crt = task_get_current();
    szt size = (szt)task_get_stack_element(crt, 0); 
    PROCESS *proc = task_get_process(crt);
    return (int)process_malloc(proc, size);
}

static int _int80h_cmd6_free(struct interrupt_frame *fp) {
    TASK *crt = task_get_current();
    void *ptr = task_get_stack_element(crt, 0); 
    PROCESS *proc = task_get_process(crt);
    process_free(proc, ptr);
    return STATUS_OK;   // no return code expected
}

static int _int80h_cmd7_proc_query_child(struct interrupt_frame *fp) {
    TASK *crt = task_get_current();
    pid_t pid = (pid_t)task_get_stack_element(crt, 0);
    PROCESS *proc = task_get_process(crt);

    enum process_child_state state;
    int res = process_get_child_state(proc, pid, &state);
    if (res != STATUS_OK) return res; // are you even related?

    if (state != CHILD_STATE_TERMINATED && state != CHILD_STATE_EXCEPTION)
        return state; // no point in reading the return code

    // we are sure the child terminated so we can read the return code
    void *code_out_user = task_get_stack_element(crt, 1); 
    int *code_out_phys = (int*)task_resolve_virtual_address(crt, code_out_user);
    res = process_get_child_exit_code(proc, pid, code_out_phys);

    // clear the child state to allow the child info slot to be overwritten in the future
    process_set_child_state(proc, pid, CHILD_STATE_NONE);

    if (res != STATUS_OK) return CHILD_STATE_NONE;

    return (int)state;
}

static int _int80h_cmd8_unused(struct interrupt_frame *fp) {
    return STATUS_OK;
}

static int _int80h_cmd9_proc_list(struct interrupt_frame *fp) {
    TASK *crt = task_get_current();
    void *list_out_user = task_get_stack_element(crt, 0);
    int list_max = (int)task_get_stack_element(crt, 1);  
    if (list_max <= 0) return -STATUS_INVALID_ARG_ERROR;
    pid_t *list_out_phys = (pid_t*)task_resolve_virtual_address(crt, list_out_user);
    return process_list(list_out_phys, list_max);
}

static int _int80h_cmd10_proc_get_name(struct interrupt_frame *fp) {
    TASK *crt = task_get_current();
    pid_t pid = (pid_t)task_get_stack_element(crt, 0);
    PROCESS *proc = process_get((int)pid);
    if (!proc) return -STATUS_INVALID_ARG_ERROR;

    void *name_out_user = task_get_stack_element(crt, 1);
    int name_max = (int)task_get_stack_element(crt, 2);
    if (name_max <= 0) return -STATUS_INVALID_ARG_ERROR;

    char *name_out_phys = (char*)task_resolve_virtual_address(crt, name_out_user);
    strncpy(name_out_phys, process_get_name(proc), name_max);
    return STATUS_OK;
}

static int _int80h_cmd11_proc_signal(struct interrupt_frame *fp) {
    TASK *crt = task_get_current();
    PROCESS *parent = process_get_parent(task_get_process(crt));
    pid_t pid = (pid_t)task_get_stack_element(crt, 0);
    if (pid == 0)
        return -STATUS_FORBIDDEN;   // the audacity to even attempt such a thing!

    int signal = (int)task_get_stack_element(crt, 1);

    if (signal < 0) return -STATUS_INVALID_ARG_ERROR;

    PROCESS *proc = process_get(pid);
    if (!proc) return -STATUS_INVALID_ARG_ERROR;

    switch (signal) {
        case SIG_NONE:
            // do nothing
            break;

        case SIG_KILL:
            if (proc == parent) 
                return -STATUS_FORBIDDEN;   // cannot kill parents (even if the may deserve it)
            pid_t pid = process_get_pid(proc);
            process_set_child_state(parent, pid, CHILD_STATE_TERMINATED);
            process_set_child_exit_code(parent, pid, -2000);
            return process_terminate(proc);

        default:    // signal not supported (yet?)
            return -STATUS_UNSUPPORTED_ERROR;
    }

    return STATUS_OK;
}

static int _int80h_cmd12_proc_get_self_pid(struct interrupt_frame *fp) {
    TASK *crt = task_get_current();
    PROCESS *proc = task_get_process(crt);
    return process_get_pid(proc);
}

static int _int80h_cmd13_proc_bring_to_front(struct interrupt_frame *fp) {
    TASK *crt = task_get_current();
    pid_t pid = (pid_t)task_get_stack_element(crt, 0);
    if (pid == 0)
        return -STATUS_FORBIDDEN; // nothing to see here, move on!
    PROCESS *proc = process_get(pid);
    return process_switch(proc);
}