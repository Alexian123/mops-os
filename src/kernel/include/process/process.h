#ifndef __PROCESS_H__
#define __PROCESS_H__

#include <types.h>

struct keyboard_buffer;
struct task;

typedef struct process PROCESS;

PROCESS* process_load(const char *filename);
PROCESS* process_get_current(void);
PROCESS* process_get(int pid);

int process_switch(PROCESS *proc);

struct keyboard_buffer* process_get_keyboard_buffer(PROCESS *proc);
void* process_get_program_entry(PROCESS *proc);
struct task* process_get_main_task(PROCESS *proc);

void process_set_args(PROCESS *proc, int argc, char **argv);
int process_get_argc(PROCESS *proc);
char** process_get_argv(PROCESS *proc);

void* process_malloc(PROCESS *proc, szt size);
void process_free(PROCESS *proc, void *ptr);

#endif