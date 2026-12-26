#ifndef __PROCESS_H__
#define __PROCESS_H__

#include <types.h>

struct keyboard_buffer;
struct task;

typedef struct process PROCESS;
typedef int pid_t;

enum process_child_state
{
    CHILD_STATE_NONE            = 0,          // no child process
    CHILD_STATE_IDLE            = 1,          // child is idle
    CHILD_STATE_RUNNING         = 2,          // child is running
    CHILD_STATE_TERMINATED      = 3,          // child has terminated
    CHILD_STATE_EXCEPTION       = 4           // child has terminated with exception
};

void process_load_first(void);

PROCESS* process_load(const char *filename, PROCESS *parent);
PROCESS* process_get_current(void);
PROCESS* process_get(pid_t pid);
PROCESS* process_get_parent(PROCESS *proc);

int process_switch(PROCESS *proc);
int process_terminate(PROCESS *proc);

pid_t process_get_pid(PROCESS *proc);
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

int process_set_child_state(PROCESS *proc, pid_t child_pid, enum process_child_state state);
int process_get_child_state(PROCESS *proc, pid_t child_pid, enum process_child_state *state_out);

int process_set_child_exit_code(PROCESS *proc, pid_t child_pid, int exit_code);
int process_get_child_exit_code(PROCESS *proc, pid_t child_pid, int *exit_code_out);

int process_list(pid_t *list_out, int max);

#endif