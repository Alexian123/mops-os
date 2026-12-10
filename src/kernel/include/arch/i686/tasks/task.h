#ifndef __TASK_H__
#define __TASK_H__

struct process;
struct interrupt_frame;
struct paging_4gb_directory;

typedef struct task TASK;

TASK* task_create(struct process *proc);
void task_destroy(TASK *task);

TASK* task_get_current(void);
TASK* task_get_next(void);

struct paging_4gb_directory* task_get_page_dir(TASK *task);

void task_run_big_bang(void);
int task_switch(TASK *task);
int task_resume(void);
void task_current_save_state(struct interrupt_frame *fp);
int task_copy_str_to_kernel(struct task *task, void *task_src, void *kernel_dst, int max);

#endif