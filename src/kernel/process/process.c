#include <process/process.h>

#include <arch/i686/tasks/task.h>
#include <arch/i686/paging.h>

#include <keyboard.h>
#include <memory/kheap.h>
#include <fs/file.h>
#include <types.h>
#include <status.h>

#include <libk/string.h>

struct process
{
    u32 pid;
    char name[PATH_MAX_LEN];
    TASK *main;
    void *mem_allocs[MAX_PROCESS_MEM_ALLOCS];
    void *ptr;          // phys address of proc memory
    void *stack;        // phys address of proc stack
    u32 size;           // limit of 'ptr'
    struct keyboard_buffer kbd_buff;
};

static struct process *crt_proc = NULL;
static struct process *procs_arr[MAX_PROCESSES];

static void _process_init(struct process *proc);
static int _process_map_memory(struct process *proc);
static int _process_map_bin(struct process *proc);
static int _process_load_data(const char *filename, struct process *proc);
static int _process_load_bin(const char *filename, struct process *proc);
static int _process_load_for_slot(const char *filename, struct process **proc, int slot);
static int _process_find_free_slot(void);

PROCESS* process_load(const char *filename) {
    int slot = _process_find_free_slot();
    if (slot < 0) {
        return ERR_PTR(-STATUS_NO_MEMORY_ERROR);
    }
    PROCESS *proc = NULL;
    int res = _process_load_for_slot(filename, &proc, slot);
    if (res != STATUS_OK) {
        return ERR_PTR(res);
    } 
    return proc;
}

PROCESS* process_get_current(void) {
    return crt_proc;
}

PROCESS* process_get(int pid) {
    if (pid < 0 || pid >= MAX_PROCESSES)
        return NULL;
    return procs_arr[pid];
}

int process_switch(PROCESS *proc) {
    // TODO: save current process state
    crt_proc = proc;
    return STATUS_OK;
}

struct keyboard_buffer* process_get_keyboard_buffer(PROCESS *proc) {
    if (!proc) return NULL;
    return &proc->kbd_buff;
}

static void _process_init(struct process *proc) {
    if (!proc) return;
    memset(proc, 0, sizeof(*proc));
}

static int _process_map_memory(struct process *proc) {
    if (!proc) return -STATUS_INVALID_ARG_ERROR;

    // TODO: map based on file type
    int res = _process_map_bin(proc);
    if (res != STATUS_OK) return res;

    // map stack
    PAGING_4GB_DIR *page_dir = task_get_page_dir(proc->main);
    res = paging_map_to(
        page_dir, 
        (void*)PROGRAM_VIRTUAL_STACK_END, 
        proc->stack,
        paging_align_address((void*)((char*)proc->stack + PROGRAM_VIRTUAL_STACK_SIZE)),
        PAGING_IS_PRESENT | PAGING_IS_WRITEABLE | PAGING_ACCESS_FROM_ALL 
    );

    return res;
}

static int _process_map_bin(struct process *proc) {
    if (!proc || !proc->main || !proc->ptr) 
        return -STATUS_INVALID_ARG_ERROR;

    PAGING_4GB_DIR* page_dir = task_get_page_dir(proc->main);
    if (!page_dir) {
        return -STATUS_NO_MEMORY_ERROR;
    }

    void *aligned_addr = paging_align_address((u8*)proc->ptr + proc->size);
    int res = paging_map_to(
        page_dir, 
        (void*)PROGRAM_VIRTUAL_ADDRESS, 
        proc->ptr, 
        aligned_addr,
        PAGING_IS_PRESENT | PAGING_IS_WRITEABLE | PAGING_ACCESS_FROM_ALL
    );
    
    return res;
}

static int _process_load_data(const char *filename, struct process *proc) {
    if (!filename || !proc) return -STATUS_INVALID_ARG_ERROR;
    // TODO: load based on file type (ELF, raw binary etc.)
    return _process_load_bin(filename, proc);
}

static int _process_load_bin(const char *filename, struct process *proc) {
    if (!filename || !proc) return -STATUS_INVALID_ARG_ERROR;

    PATH *path = path_parse(filename);
    if (!path) return -STATUS_BAD_PATH_ERROR;

    struct filestat stat;
    int res = fs_fstat(path, &stat);
    if (res != STATUS_OK) {
        res = -STATUS_IO_ERROR;
        goto out;
    }

    fd_t fd = fs_fopen(path, FILE_MODE_READ);
    if (fd < 1) {
        res = -STATUS_IO_ERROR;
        goto out;
    }

    void *prog_bytes = kzalloc(stat.size);
    if (!prog_bytes) {
        res = -STATUS_NO_MEMORY_ERROR;
        goto out;
    }

    if (fs_fread(prog_bytes, stat.size, 1, fd) != 1) {
        res = -STATUS_IO_ERROR;
        goto out;
    }

    proc->ptr = prog_bytes;
    proc->size = stat.size;

out:
    fs_fclose(fd);
    path_destroy(path);
    return res;
}

static int _process_load_for_slot(const char *filename, struct process **proc_out, int slot) {
    if (!filename || !proc_out || slot < 0 || slot >= MAX_PROCESSES)
        return -STATUS_INVALID_ARG_ERROR;

    TASK *task = NULL;
    struct process *process = NULL;
    void *stack_ptr = NULL;

    process = kzalloc(sizeof(struct process));
    if (!process) {
        return -STATUS_NO_MEMORY_ERROR;
    }

    _process_init(process);
    int res = _process_load_data(filename, process);
    if (res != STATUS_OK) {
        return res;
    }

    stack_ptr = kzalloc(PROGRAM_VIRTUAL_STACK_SIZE);
    if (!stack_ptr) {
        // TODO: free the process data
        return -STATUS_NO_MEMORY_ERROR;
    }

    strncpy(process->name, filename, sizeof(process->name));
    process->stack = stack_ptr;
    process->pid = slot;

    // create the task
    task = task_create(process);
    if (IS_ERR(task)) {
        // TODO: free the process data
        return PTR_ERR(task);
    }

    process->main = task;

    res = _process_map_memory(process);
    if (res != STATUS_OK) {
        // TODO: free the process data
        task_destroy(task);
        return -STATUS_NO_MEMORY_ERROR;
    }

    *proc_out  = process;
    procs_arr[slot] = process;
    return STATUS_OK;
}

static int _process_find_free_slot(void) {
    for (int i = 0; i < MAX_PROCESSES; ++i) {
        if (procs_arr[i] == NULL)
            return i;
    }
    return -STATUS_NO_MEMORY_ERROR;
}