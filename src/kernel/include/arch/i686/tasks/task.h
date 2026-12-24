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

struct process* task_get_process(TASK *task);
struct paging_4gb_directory* task_get_page_dir(TASK *task);

void task_run_big_bang(void);
void task_run_next(void);
int task_switch(TASK *task);
int task_resume_current(void);
void task_current_save_state(struct interrupt_frame *fp);
void task_return_to_userspace(TASK *task);

void* task_get_stack_element(TASK *task, int index);
int task_copy_str_to_kernel(TASK *task, void *task_src, void *kernel_dst, int max);
int task_copy_bytes_to_kernel(TASK *task, void *task_src, void *kernel_dst, int count);
void* task_resolve_virtual_address(TASK *task, void *vaddr);

#endif