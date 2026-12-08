#ifndef __TASK_H__
#define __TASK_H__

#include <common.h>
#include <tasks/process.h>

typedef struct task TASK;

TASK* task_create(PROCESS *proc);
void task_destroy(TASK *task);

TASK* task_get_current(void);
TASK* task_get_next(void);

u32* task_get_page_dir(TASK *task);

void task_run_big_bang(void);
int task_switch(TASK *task);
int task_resume(void);

#endif