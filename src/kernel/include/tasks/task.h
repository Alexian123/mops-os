#ifndef __TASK_H__
#define __TASK_H__

typedef struct task TASK;

TASK* task_create(void);
void task_destroy(TASK *task);

TASK* task_get_current(void);
TASK* task_get_next(void);

#endif