#ifndef __PROCESS_H__
#define __PROCESS_H__

#include <types.h>

struct keyboard_buffer;
struct task;

typedef struct process PROCESS;

enum process_child_state
{
    CHILD_STATE_INVALID = 0,          // process is invalid
    CHILD_STATE_CHILDFREE = 1,        // process has no child
    CHILD_STATE_RUNNING = 2,          // process has child and it is running
    CHILD_STATE_TERMINATED = 3,       // process has child and it terminated
    CHILD_STATE_EXCEPTION = 4         // process has child and it terminated with exception
};

PROCESS* process_load(const char *filename, PROCESS *parent);
PROCESS* process_get_current(void);
PROCESS* process_get(int pid);
PROCESS* process_get_parent(PROCESS *proc);

int process_switch(PROCESS *proc);
int process_terminate(PROCESS *proc);

u32 process_get_pid(PROCESS *proc);
struct keyboard_buffer* process_get_keyboard_buffer(PROCESS *proc);
void* process_get_program_entry(PROCESS *proc);
struct task* process_get_main_task(PROCESS *proc);
const char* process_get_name(PROCESS *proc);

void process_set_args(PROCESS *proc, int argc, char **argv);
int process_get_argc(PROCESS *proc);
char** process_get_argv(PROCESS *proc);

void* process_malloc(PROCESS *proc, szt size);
void process_free(PROCESS *proc, void *ptr);

void process_putc(PROCESS *proc, char c);

enum process_child_state process_get_child_state(PROCESS *proc);
void process_notify_child_started(PROCESS *proc);
void process_notify_child_terminated(PROCESS *proc, int exit_code);
void process_notify_child_exception(PROCESS *proc, int exception_no);
void process_reset_child_state(PROCESS *proc);
int process_get_child_exit_code(PROCESS *proc);
int process_list(u32 *list_out, int max);

#endif