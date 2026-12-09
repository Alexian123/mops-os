#ifndef __TASK_H__
#define __TASK_H__

#include <tasks/process.h>
#include <memory/paging.h>

struct interrupt_frame;

typedef struct task TASK;

TASK* task_create(PROCESS *proc);
void task_destroy(TASK *task);

TASK* task_get_current(void);
TASK* task_get_next(void);

PAGING_4GB_DIR* task_get_page_dir(TASK *task);

void task_run_big_bang(void);
int task_switch(TASK *task);
int task_resume(void);
void task_current_save_state(struct interrupt_frame *fp);

#endif