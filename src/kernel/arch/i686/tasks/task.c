#include <arch/i686/tasks/task.h>
#include <arch/i686/common.h>
#include <arch/i686/paging.h>
#include <arch/i686/kernel_utils.h>
#include <arch/i686/interrupts/idt.h>
#include <arch/i686/paging.h>

#include <memory/kheap.h>
#include <process/process.h>
#include <status.h>
#include <config.h>

#include <libk/string.h>

struct registers
{
    u32 edi;
    u32 esi;
    u32 ebp;
    u32 ebx;
    u32 edx;
    u32 ecx;
    u32 eax;

    u32 ip;
    u32 cs;
    u32 flags;
    u32 esp;
    u32 ss;
};

struct task
{
    PAGING_4GB_DIR *page_dir;
    struct registers regs;
    PROCESS *proc;
    struct task *next;
    struct task *prev;
};

static struct task *crt_task = NULL;
static struct task *task_head = NULL;   // linked list start
static struct task *task_tail = NULL;   // linked list end

extern void ASMCALL task_restore_gp_regs(struct registers *regs);
extern void ASMCALL task_set_user_segment_regs(void);
extern void ASMCALL task_return(struct registers *regs);

static int _task_init(struct task *task, PROCESS *proc) {
    if (!task) return -STATUS_INVALID_ARG_ERROR;
    memset(task, 0, sizeof(*task));

    // map the entire 4GB to itself
    task->page_dir = paging_create_4gb_dir(PAGING_IS_PRESENT | PAGING_ACCESS_FROM_ALL);
    if (task->page_dir == NULL) {
        return -STATUS_NO_MEMORY_ERROR;
    }

    task->regs.ip = (u32)process_get_program_entry(proc);
    task->regs.ss = USER_DATA_SEGMENT;
    task->regs.cs = USER_CODE_SEGMENT;
    task->regs.esp = PROGRAM_VIRTUAL_STACK_START;
    task->proc = proc;
    return STATUS_OK;
}

static void _task_list_remove(struct task *task) {
    if (!task) return;

    if (task->prev) {
        task->prev->next = task->next;
    }

    if (task == task_head) {
        task_head = task->next;
    }

    if (task == task_tail) {
        task_tail = task->prev;
    }

    if (task == crt_task) {
        crt_task = task_get_next();
    }
}

static void _task_save_state(struct task *task, struct interrupt_frame *fp) {
    if (!task || !fp) return;
    task->regs.ip = fp->ip;
    task->regs.cs = fp->cs;
    task->regs.flags = fp->flags;
    task->regs.esp = fp->esp;
    task->regs.ss = fp->ss;
    task->regs.eax = fp->eax;
    task->regs.ebp = fp->ebp;
    task->regs.ebx = fp->ebx;
    task->regs.ecx = fp->ecx;
    task->regs.edi = fp->edi;
    task->regs.edx = fp->edx;
    task->regs.esi = fp->esi;
}

TASK* task_create(PROCESS *proc) {
    TASK *task = (TASK*)kzalloc(sizeof(struct task));
    if (!task) return ERR_PTR(-STATUS_NO_MEMORY_ERROR);

    int res = _task_init(task, proc);
    if (IS_ERR(res)) {
        task_destroy(task);
        return ERR_PTR(res);
    }

    if (!task_head) {
        task_head = task;
        task_tail = task;
        crt_task = task;
    } else {
        task_tail->next = task;
        task->prev = task_tail;
        task_tail = task;
    }
    
    return task;
}

void task_destroy(TASK *task) {
    if (!task) return;
    if (task->page_dir) {
        paging_destroy_4gb_dir(task->page_dir);
    }
    _task_list_remove(task);
    kfree(task);
}

TASK* task_get_current(void) {
    return crt_task;
}

TASK* task_get_next(void) {
    if (!crt_task) return NULL;
    if (crt_task->next) {
        return crt_task->next;
    }
    return task_head;
}

struct process* task_get_process(TASK *task) {
    if (!task) return NULL;
    return task->proc;
}

PAGING_4GB_DIR* task_get_page_dir(TASK *task) {
    if (!task) return NULL;
    return task->page_dir;
}

struct registers* task_get_registers(TASK *task) {
    if (!task) return NULL;
    return &task->regs;
}

void task_run_big_bang(void) {
    if (!crt_task || !task_head)
        kernel_panic("Big Bang: No task to run!");
    task_switch(task_head);
    task_return(&task_head->regs);
}

void task_run_next(void) {
    TASK *next = task_get_next();
    if (!next)
        kernel_panic("No task to run next!");
    task_switch(next);
    task_return(&next->regs);
}

int task_switch(TASK *task) {
    if (!task) return -STATUS_INVALID_ARG_ERROR;
    if (!task->page_dir) return -STATUS_UNSUPPORTED_ERROR;
    crt_task = task;
    paging_switch(task->page_dir);
    return STATUS_OK;
}

int task_resume_current(void) {
    task_set_user_segment_regs();
    return task_switch(crt_task);  // switch page dir
}

void task_current_save_state(struct interrupt_frame *fp) {
    if (!crt_task) {
        kernel_panic("No current task available to save the state!");
    }
    _task_save_state(crt_task, fp);
}

void task_return_to_userspace(TASK *task) {
    if (!task) {
        kernel_panic("No task provided for return to userspaces!");
    }
    task_return(&task->regs);
}

void* task_get_stack_element(TASK *task, int index) {
    if (!task || index < 0 || index >= PROGRAM_VIRTUAL_STACK_SIZE)
        kernel_panic("Failed to get task stack element due to invalid argument(s)!");

    u32 *esp = (u32*) task->regs.esp;
    task_set_user_segment_regs();
    paging_switch(task->page_dir);

    void *element = (void*)esp[index];

    kernel_resume();

    return element;
}

int task_copy_str_to_kernel(TASK *task, void *task_src, void *kernel_dst, int max) {
    if (max <= 0 || max > PAGING_PAGE_SIZE)
        return -STATUS_INVALID_ARG_ERROR;

    char *buf = kzalloc(max);
    if (!buf) return -STATUS_NO_MEMORY_ERROR;

    int res = STATUS_OK;
    u32 old_entry = paging_get(task->page_dir, buf);
    if (old_entry == 0) {
        res = -STATUS_IO_ERROR;
        goto out;
    }

    res = paging_map_page(task->page_dir, buf, buf, PAGING_IS_WRITEABLE | PAGING_IS_PRESENT | PAGING_ACCESS_FROM_ALL);
    if (res != STATUS_OK) {
        res = -STATUS_IO_ERROR;
        goto out;
    }

    paging_switch(task->page_dir);
    strncpy(buf, task_src, max);
    kernel_resume();

    res = paging_set(task->page_dir, buf, old_entry);
    if (res != STATUS_OK) {
        res = -STATUS_IO_ERROR;
        goto out;
    }

    strncpy(kernel_dst, buf, max);

out:
    kfree(buf);
    return res;
} 

int task_copy_bytes_to_kernel(TASK *task, void *task_src, void *kernel_dst, int count) {
    if (count <= 0 || count > PAGING_PAGE_SIZE)
        return -STATUS_INVALID_ARG_ERROR;

    void *buf = kzalloc(count);
    if (!buf) return -STATUS_NO_MEMORY_ERROR;

    int res = STATUS_OK;
    u32 old_entry = paging_get(task->page_dir, buf);
    if (old_entry == 0) {
        res = -STATUS_IO_ERROR;
        goto out;
    }

    res = paging_map_page(task->page_dir, buf, buf, PAGING_IS_WRITEABLE | PAGING_IS_PRESENT | PAGING_ACCESS_FROM_ALL);
    if (res != STATUS_OK) {
        res = -STATUS_IO_ERROR;
        goto out;
    }

    paging_switch(task->page_dir);
    memcpy(buf, task_src, count);
    kernel_resume();

    res = paging_set(task->page_dir, buf, old_entry);
    if (res != STATUS_OK) {
        res = -STATUS_IO_ERROR;
        goto out;
    }

    memcpy(kernel_dst, buf, count);

out:
    kfree(buf);
    return res;
} 

void* task_resolve_virtual_address(TASK *task, void *vaddr) {
    if (!task || !vaddr) return NULL;
    return paging_get_physical_address(task->page_dir, vaddr);
}