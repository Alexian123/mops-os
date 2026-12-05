#include <tasks/task.h>
#include <common.h>
#include <memory/paging.h>
#include <memory/kheap.h>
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
    PAGING_4GB_CHUNK *page_dir;
    struct registers regs;
    struct task *next;
    struct task *prev;
};

static struct task *crt_task = NULL;
static struct task *task_head = NULL;   // linked list start
static struct task *task_tail = NULL;   // linked list end

static int _task_init(struct task *task) {
    if (!task) return -STATUS_INVALID_ARG_ERROR;
    memset(task, 0, sizeof(*task));

    // map the entire 4GB to itself
    task->page_dir = paging_create_4gb_chunk(PAGING_IS_PRESENT | PAGING_ACCESS_FROM_ALL);
    if (task->page_dir == NULL) {
        return -STATUS_NO_MEMORY_ERROR;
    }

    task->regs.ip = PROGRAM_VIRTUAL_ADDRESS;
    task->regs.ss = USER_DATA_SEGMENT;
    task->regs.esp = PROGRAM_VIRTUAL_STACK_START;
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

TASK* task_create(void) {
    TASK *task = (TASK*)kzalloc(sizeof(struct task));
    if (!task) return ERR_PTR(-STATUS_NO_MEMORY_ERROR);

    int res = _task_init(task);
    if (IS_ERR(res)) {
        task_destroy(task);
        return ERR_PTR(res);
    }

    if (!task_head) {
        task_head = task;
        task_tail = task;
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
        paging_destroy_4gb_chunk(task->page_dir);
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