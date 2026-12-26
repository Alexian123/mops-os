#include <process/process.h>

#include <arch/i686/drivers/vga_text.h>
#include <arch/i686/tasks/task.h>
#include <arch/i686/paging.h>
#include <arch/i686/kernel_utils.h>

#include <process/loader/elf_loader.h>
#include <keyboard.h>
#include <memory/kheap.h>
#include <fs/file.h>
#include <status.h>
#include <types.h>
#include <config.h>

#include <libk/string.h>

#define EXEC_FILE_TYPE_INVALID      0x00
#define EXEC_FILE_TYPE_BINARY       0x01
#define EXEC_FILE_TYPE_ELF          0x02

struct process_alloc
{
    void *phys_base;
    void *phys_end;
};

struct process_args
{
    int argc;
    char **argv;
};

struct child_process_info
{
    pid_t pid;
    enum process_child_state state;
    int exit_code;  // return code of child process, only valid if child_state is 3 or 4
                    // if child_state is 4, the code represents the exception number
};

struct process
{
    pid_t pid;
    char name[PATH_MAX_LEN];
    TASK *main;
    struct process_alloc mem_allocs[MAX_PROCESS_MEM_ALLOCS];
    struct process_args args;

    struct process *parent;  // NULL only for first process creted by kernel
    struct child_process_info children[MAX_PROCESS_CHILDREN];

    u8 filetype;
    union 
    {
        void *ptr;          // phys address of proc memory for binary files
        ELF_FILE *elf;      // elf file ptr
    };

    void *stack;        // phys address of proc stack
    u32 size;           // limit of 'ptr'

    struct keyboard_buffer kbd_buff;
    struct vga_buffer vga_buff;
};

static struct process *crt_proc = NULL;
static struct process *procs_arr[MAX_PROCESSES];

static void _process_init(struct process *proc);
static int _process_map_memory(struct process *proc);
static int _process_map_bin(struct process *proc);
static int _process_map_elf(struct process *proc);
static int _process_load_data(const char *filename, struct process *proc);
static int _process_load_bin(const char *filename, struct process *proc);
static int _process_load_elf(const char *filename, struct process *proc);
static int _process_load_for_slot(const char *filename, struct process **proc, int slot);
static int _process_find_free_slot(void);
static int _process_find_free_mem_alloc_slot(struct process *proc);
static int _process_free_mem_allocs(struct process *proc);
static int _process_free_data(struct process *proc);
static int _process_init_child_info(struct process *proc, pid_t child_pid);
static struct child_process_info* _process_find_child_info(struct process *proc, pid_t child_pid);

PROCESS* process_load(const char *filename, PROCESS *parent) {
    if (!filename)
        return ERR_PTR(-STATUS_INVALID_ARG_ERROR);
    if (crt_proc && !parent)
        kernel_panic("Non-first process must have a parent!");

    // ensure the init process is not started more than once
    if (procs_arr[0] != NULL) {
        if (strneq(procs_arr[0]->name, filename, sizeof(procs_arr[0]->name))) {
            return ERR_PTR(-STATUS_FORBIDDEN);
        }
    }

    int slot = _process_find_free_slot();
    if (slot < 0) {
        return ERR_PTR(-STATUS_NO_MEMORY_ERROR);
    }
    
    PROCESS *proc = NULL;
    int res = _process_load_for_slot(filename, &proc, slot);
    if (res != STATUS_OK) {
        return ERR_PTR(res);
    }

    // inform parent of child's birth
    if (parent) {
        _process_init_child_info(parent, proc->pid);
    }
    
    proc->parent = parent;
    return proc;
}

PROCESS* process_get_current(void) {
    return crt_proc;
}

PROCESS* process_get(pid_t pid) {
    if (pid < 0 || pid >= MAX_PROCESSES)
        return NULL;
    return procs_arr[pid];
}

PROCESS* process_get_parent(PROCESS *proc) {
    if (!proc) return NULL;
    return proc->parent;
}

int process_switch(PROCESS *proc) {
    if (!proc) return -STATUS_INVALID_ARG_ERROR;
    
    // save crt proc vga buffer
    if (crt_proc) {
        vga_save_buffer(&crt_proc->vga_buff);
    }

    // load new proc vga buffer
    vga_load_buffer(&proc->vga_buff);

    crt_proc = proc;
    return STATUS_OK;
}

int process_terminate(PROCESS *proc) {
    if (!proc) return -STATUS_INVALID_ARG_ERROR;

    // check if first process
    if (proc->parent == NULL) {
        kernel_panic("Attempted to terminate the first process!");
    }

    // kill all running children recursively (no witnesses)
    int res = 0;
    PROCESS *child = NULL;
    for (int i = 0; i < MAX_PROCESS_CHILDREN; ++i) {
        if (proc->children[i].state == CHILD_STATE_RUNNING) {
            child = process_get(proc->children[i].pid);
            if (child) {
                res = process_terminate(child);
                if (res != STATUS_OK)
                    return res;
            } 
        }
    }

    res = _process_free_mem_allocs(proc);
    if (res != STATUS_OK) {
        return res;
    }

    res = _process_free_data(proc);
    if (res != STATUS_OK) {
        return res;
    }

    if (proc->stack) {
        kfree(proc->stack);
        proc->stack = NULL;
    }

    if (proc->main) {
        task_destroy(proc->main);
        proc->main = NULL;
    }

    if (proc->pid < 0 || proc->pid >= MAX_PROCESSES)
        return -STATUS_INVALID_ARG_ERROR;
    procs_arr[proc->pid] = NULL;

    if (crt_proc == proc) {
        // switch to parent process
        process_switch(proc->parent);
    }

    kfree(proc);
    return STATUS_OK;
}

pid_t process_get_pid(PROCESS *proc) {
    if (!proc) return -1;
    return proc->pid;
}

struct keyboard_buffer* process_get_keyboard_buffer(PROCESS *proc) {
    if (!proc) return NULL;
    return &proc->kbd_buff;
}

void* process_get_program_entry(PROCESS *proc) {
    if (!proc || proc->filetype != EXEC_FILE_TYPE_ELF) 
        return (void*)PROGRAM_VIRTUAL_ADDRESS;
    return elf_get_program_entry(proc->elf);
}

struct task* process_get_main_task(PROCESS *proc) {
    if (!proc) return NULL;
    return proc->main;
}

const char* process_get_name(PROCESS *proc) {
    if (!proc) return NULL;
    return proc->name;
}

void process_set_args(PROCESS *proc, int argc, char **argv) {
    if (!proc || argc < 1 || !argv || !*argv)
        return;
    proc->args.argc = argc;
    proc->args.argv = argv;
}

int process_get_argc(PROCESS *proc) {
    if (!proc) return -STATUS_INVALID_ARG_ERROR;
    return proc->args.argc;
}

char** process_get_argv(PROCESS *proc) {
    if (!proc) return NULL;
    return proc->args.argv;
}

void* process_malloc(PROCESS *proc, szt size) {
    if (!proc && size == 0) return NULL; 

    int slot = _process_find_free_mem_alloc_slot(proc);
    if (slot < 0) {
        return NULL;
    }

    void *ptr = kmalloc(size);
    if (!ptr) return NULL;

    PAGING_4GB_DIR *dir = task_get_page_dir(proc->main);
    void *aligned_phys_end = paging_align_address((void*)((uptr)ptr + size));
    int res = paging_map_to(
        dir, 
        ptr, 
        ptr, 
        aligned_phys_end, 
        PAGING_IS_PRESENT | PAGING_IS_WRITEABLE | PAGING_ACCESS_FROM_ALL
    );
    if (res != STATUS_OK) {
        kfree(ptr);
        return NULL;
    }

    proc->mem_allocs[slot].phys_base = ptr;
    proc->mem_allocs[slot].phys_end = aligned_phys_end;
    return ptr;
}

void process_free(PROCESS *proc, void *ptr) {
    if (!proc || !ptr) return;
    for (int i = 0; i < MAX_PROCESS_MEM_ALLOCS; ++i) {
        struct process_alloc *alloc = &proc->mem_allocs[i];
        if ((uptr)alloc->phys_base == (uptr)ptr) {
            PAGING_4GB_DIR *dir = task_get_page_dir(proc->main);
            int res = paging_map_to(
                dir, 
                ptr, 
                ptr, 
                alloc->phys_end, 
                0x00
            );
            
            if (res != STATUS_OK) {
                kernel_panic("Failed to unmap process memory!");
            }

            alloc->phys_base = NULL;
            alloc->phys_end = NULL;
            kfree(ptr);
        }
    }
}

void process_putc(PROCESS *proc, char c) {
    if (!proc) return;
    if (proc == crt_proc) {
        vga_putc(c);
    } else {
        vga_putc_external(c, &proc->vga_buff);
    }
}

int process_set_child_state(PROCESS *proc, pid_t child_pid, enum process_child_state state) {
    if (!proc || child_pid <= 0) return -STATUS_INVALID_ARG_ERROR;
    struct child_process_info *info = _process_find_child_info(proc, child_pid);
    if (!info) return -STATUS_INVALID_ARG_ERROR;  // child not present
    info->state = state;
    return STATUS_OK;
}

int process_get_child_state(PROCESS *proc, pid_t child_pid, enum process_child_state *state_out) {
    if (!proc || child_pid <= 0 || !state_out) return -STATUS_INVALID_ARG_ERROR;
    struct child_process_info *info = _process_find_child_info(proc, child_pid);
    if (!info) return -STATUS_INVALID_ARG_ERROR;  // child not present
    *state_out = info->state;
    return STATUS_OK;
}

int process_set_child_exit_code(PROCESS *proc, pid_t child_pid, int exit_code) {
    if (!proc || child_pid <= 0) return -STATUS_INVALID_ARG_ERROR;
    struct child_process_info *info = _process_find_child_info(proc, child_pid);
    if (!info) return -STATUS_INVALID_ARG_ERROR;  // child not present
    info->exit_code = exit_code;
    return STATUS_OK;
}

int process_get_child_exit_code(PROCESS *proc, pid_t child_pid, int *exit_code_out) {
    if (!proc || child_pid <= 0 || !exit_code_out) return -STATUS_INVALID_ARG_ERROR;
    struct child_process_info *info = _process_find_child_info(proc, child_pid);
    if (!info) return -STATUS_INVALID_ARG_ERROR;  // child not present
    *exit_code_out = info->exit_code;
    return STATUS_OK;
}

int process_list(pid_t *list_out, int max) {
    if (!list_out) return -STATUS_INVALID_ARG_ERROR;
    if (max <= 0 || max > MAX_PROCESSES) return -STATUS_INVALID_ARG_ERROR;
    int count = 0;
    for (int i = 0; i < max; ++i) {
        if (procs_arr[i]) {
            *list_out = procs_arr[i]->pid;
            ++list_out;
            ++count;
        }
    }
    return count;
}

static void _process_init(struct process *proc) {
    if (!proc) return;
    memset(proc, 0, sizeof(*proc));
}

static int _process_map_memory(struct process *proc) {
    if (!proc) return -STATUS_INVALID_ARG_ERROR;

    int res = STATUS_OK;
    switch (proc->filetype) {
        case EXEC_FILE_TYPE_ELF:
            res = _process_map_elf(proc);
            break;

        case EXEC_FILE_TYPE_BINARY:
            res = _process_map_bin(proc);
            break;

        case EXEC_FILE_TYPE_INVALID:
            return -STATUS_INVALID_ARG_ERROR;

        default:
            return -STATUS_UNSUPPORTED_ERROR;
    }

    if (res != STATUS_OK) 
        return res;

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
    if (!proc || !proc->main || proc->filetype != EXEC_FILE_TYPE_BINARY || !proc->ptr) 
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

static int _process_map_elf(struct process *proc) {
    if (!proc || !proc->main || proc->filetype != EXEC_FILE_TYPE_ELF || !proc->elf) 
        return -STATUS_INVALID_ARG_ERROR;

    PAGING_4GB_DIR* page_dir = task_get_page_dir(proc->main);
    if (!page_dir) {
        return -STATUS_NO_MEMORY_ERROR;
    }

    ELF_FILE *elf = proc->elf;
    int res = elf_iter_phdr_begin(elf);
    if (res != STATUS_OK) {
        return -STATUS_UNKNOWN_ERROR;
    }

    struct elf_pheader_info phdr_info;
    res = -STATUS_UNKNOWN_ERROR;
    int iter_res;
    while ((iter_res = elf_iter_phdr_next(elf, &phdr_info)) == STATUS_OK) {
        void *aligned_base_vaddr = paging_align_address_to_lower_page(phdr_info.base_vaddr);
        void *aligned_base_phys = paging_align_address_to_lower_page(phdr_info.base_phys);
        void *aligned_end_phys = paging_align_address(phdr_info.end_phys);

        u8 flags = PAGING_IS_PRESENT | PAGING_ACCESS_FROM_ALL;
        if (phdr_info.is_writeable) {
            flags |= PAGING_IS_WRITEABLE;
        }

        res = paging_map_to(
            page_dir, 
            aligned_base_vaddr, 
            aligned_base_phys, 
            aligned_end_phys,
            flags
        );
        if (res != STATUS_OK)
            break;
    }
    
    return res;
}

static int _process_load_data(const char *filename, struct process *proc) {
    if (!filename || !proc) return -STATUS_INVALID_ARG_ERROR;
    int res = _process_load_elf(filename, proc);
    if (res == -STATUS_INVALID_FILE_FORMAT) {
        // try loading as binary
        res = _process_load_bin(filename, proc);
    }
    return res;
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
        kfree(prog_bytes);
        goto out;
    }

    proc->filetype = EXEC_FILE_TYPE_BINARY;
    proc->ptr = prog_bytes;
    proc->size = stat.size;

out:
    fs_fclose(fd);
    path_destroy(path);
    return res;
}

static int _process_load_elf(const char *filename, struct process *proc) {
    if (!filename || !proc) return -STATUS_INVALID_ARG_ERROR;

    ELF_FILE *elf = elf_load(filename);
    if (IS_ERR(elf)) {
        return PTR_ERR(elf);
    }

    proc->filetype = EXEC_FILE_TYPE_ELF;
    proc->elf = elf;

    return STATUS_OK;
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
        kfree(process);
        return res;
    }

    stack_ptr = kzalloc(PROGRAM_VIRTUAL_STACK_SIZE);
    if (!stack_ptr) {
        res = -STATUS_NO_MEMORY_ERROR;
        goto error;
    }

    strncpy(process->name, filename, sizeof(process->name));
    process->stack = stack_ptr;
    process->pid = slot;

    // create the task
    task = task_create(process);
    if (IS_ERR(task)) {
        res = PTR_ERR(task);
        goto error;
    }

    process->main = task;

    res = _process_map_memory(process);
    if (res != STATUS_OK) {
        res = -STATUS_NO_MEMORY_ERROR;
        goto error;
    }

    *proc_out  = process;
    procs_arr[slot] = process;
    return STATUS_OK;

error:
    _process_free_data(process);
    if (stack_ptr) kfree(stack_ptr);
    if (task) task_destroy(task);
    kfree(process);
    return res;
}

static int _process_find_free_slot(void) {
    for (int i = 0; i < MAX_PROCESSES; ++i) {
        if (procs_arr[i] == NULL)
            return i;
    }
    return -STATUS_NO_MEMORY_ERROR;
}

static int _process_find_free_mem_alloc_slot(struct process *proc) {
    if (!proc) return -STATUS_INVALID_ARG_ERROR;
    for (int i = 0; i < MAX_PROCESS_MEM_ALLOCS; ++i) {
        if (proc->mem_allocs[i].phys_base == NULL)
            return i;
    }
    return -STATUS_NO_MEMORY_ERROR;
}

static int _process_free_mem_allocs(struct process *proc) {
    if (!proc) return -STATUS_INVALID_ARG_ERROR;
    for (int i = 0; i < MAX_PROCESS_MEM_ALLOCS; ++i) {
        if (proc->mem_allocs[i].phys_base != NULL) {
            process_free(proc, proc->mem_allocs[i].phys_base);
        }
    }
    return STATUS_OK;
}

static int _process_free_data(struct process *proc) {
    if (!proc) return -STATUS_INVALID_ARG_ERROR;

    int res = STATUS_OK;
    switch (proc->filetype) {
        case EXEC_FILE_TYPE_ELF:
            if (proc->elf)
                elf_free(proc->elf);
            break;

        case EXEC_FILE_TYPE_BINARY:
            if (proc->ptr)
                kfree(proc->ptr);
            break;

        case EXEC_FILE_TYPE_INVALID:
            return -STATUS_INVALID_ARG_ERROR;

        default:
            return -STATUS_UNSUPPORTED_ERROR;
    }

    return res;
}

static int _process_init_child_info(struct process *proc, pid_t child_pid) {
    if (!proc || child_pid <= 0) return -STATUS_INVALID_ARG_ERROR;
    
    struct child_process_info *info = _process_find_child_info(proc, child_pid);
    if (info && info->state != CHILD_STATE_NONE) {
        return -STATUS_FORBIDDEN;   // already present
    }

    if (info) {
        // reuse slot
        info->state = CHILD_STATE_IDLE;
        return STATUS_OK;
    }

    // try to find a free slot
    for (int i = 0; i < MAX_PROCESS_CHILDREN; ++i) {
        info = &proc->children[i];
        if (info->state == CHILD_STATE_NONE) {
            info->pid = child_pid;
            info->state = CHILD_STATE_IDLE;
            return STATUS_OK;
        }
    }

    // no free slots
    return -STATUS_NO_MEMORY_ERROR;
}

static struct child_process_info* _process_find_child_info(struct process *proc, pid_t child_pid) {
    if (!proc || child_pid <= 0) return NULL;
    struct child_process_info *info = NULL;
    for (int i = 0; i < MAX_PROCESS_CHILDREN; ++i) {
        if (proc->children[i].pid == child_pid) {
            info = &proc->children[i];
            break;
        }
    }
    return info;
}