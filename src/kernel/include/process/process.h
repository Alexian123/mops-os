#ifndef __PROCESS_H__
#define __PROCESS_H__

struct keyboard_buffer;

typedef struct process PROCESS;

PROCESS* process_load(const char *filename);
PROCESS* process_get_current(void);
PROCESS* process_get(int pid);

int process_switch(PROCESS *proc);

struct keyboard_buffer* process_get_keyboard_buffer(PROCESS *proc);
void* process_get_program_entry(PROCESS *proc);

#endif