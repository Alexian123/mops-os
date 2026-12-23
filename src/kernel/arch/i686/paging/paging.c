#include <arch/i686/paging.h>
#include <arch/i686/kernel_utils.h>

#include <memory/kheap.h>
#include <status.h>

struct paging_4gb_directory
{
    u32 *entries;
};

static u32 *current_dir = NULL;

extern void ASMCALL paging_load_directory(u32 *dir); 

static int _paging_get_indices(void *vaddr, u32 *out_dir_idx, u32 *out_table_idx) {
    if (!paging_is_aligned(vaddr))  return -STATUS_INVALID_ARG_ERROR;

    if (out_dir_idx) {
        *out_dir_idx = ((u32)vaddr / (PAGING_TOTAL_ENTRIES_PER_TABLE * PAGING_PAGE_SIZE));
    }

    if (out_table_idx) {
        *out_table_idx = ((u32)vaddr % (PAGING_TOTAL_ENTRIES_PER_TABLE * PAGING_PAGE_SIZE) / PAGING_PAGE_SIZE);
    }

    return STATUS_OK;
}

PAGING_4GB_DIR* paging_create_4gb_dir(u8 flags) {
    u32 *entries = kzalloc(sizeof(u32) * PAGING_TOTAL_ENTRIES_PER_TABLE);
    if (!entries) kernel_panic("Failed to allocate memory for page directory");

    int offset = 0;
    for (int i = 0; i < PAGING_TOTAL_ENTRIES_PER_TABLE; ++i) {
        u32 *entry = kzalloc(sizeof(u32) * PAGING_TOTAL_ENTRIES_PER_TABLE);
        if (!entry) kernel_panic("Failed to allocate memory for page table");

        for (int j = 0; j < PAGING_TOTAL_ENTRIES_PER_TABLE; ++j) {
            entry[j] = (offset + (j * PAGING_PAGE_SIZE)) | flags;
        }
        offset += (PAGING_TOTAL_ENTRIES_PER_TABLE * PAGING_PAGE_SIZE);
        entries[i] = (u32)entry | flags | PAGING_IS_WRITEABLE;
    }
    
    PAGING_4GB_DIR *dir = kzalloc(sizeof(struct paging_4gb_directory));
    if (!dir) kernel_panic("Failed to allocate memory for 4GB page directory");

    dir->entries = entries;
    return dir;
}

void paging_destroy_4gb_dir(PAGING_4GB_DIR *dir) {
    if (!dir) return;
    if (dir->entries) {
        for (int i = 0; i < PAGING_TOTAL_ENTRIES_PER_TABLE; ++i) {
            u32 entry = dir->entries[i];
            u32 *table = (u32*)(entry & 0xFFFFF000);
            kfree(table);
        }
        kfree(dir->entries);
    }
    kfree(dir);
}

void paging_switch(PAGING_4GB_DIR *dir) {
    if (!dir) return;
    paging_load_directory(dir->entries);
    current_dir = dir->entries;
}

int paging_is_aligned(void *addr) {
    if (!addr) return 0;
    return ((u32)addr % PAGING_PAGE_SIZE) == 0;
}

u32 paging_get(PAGING_4GB_DIR *dir, void *vaddr) {
    if (!dir || !vaddr) return 0;
    u32 dir_index = 0;
    u32 table_index = 0;
    int res = _paging_get_indices(vaddr, &dir_index, &table_index);
    if (res != STATUS_OK) return 0;
    u32 entry = dir->entries[dir_index];
    u32 *table = (u32*)(entry & 0xFFFFF000);
    return table[table_index];
}

int paging_set(PAGING_4GB_DIR *dir, void *vaddr, u32 val) {
    if (!dir || !vaddr) return -STATUS_INVALID_ARG_ERROR;
    if (!paging_is_aligned(vaddr)) return -STATUS_INVALID_ARG_ERROR;
    
    u32 dir_idx = 0, table_idx = 0;
    int res = _paging_get_indices(vaddr, &dir_idx, &table_idx);
    if (res != STATUS_OK) return res;

    u32 entry = dir->entries[dir_idx];
    u32 *table = (u32*)(entry & 0xFFFFF000);
    table[table_idx] = val;

    return STATUS_OK;
}

int paging_map_page(PAGING_4GB_DIR *dir, void *vaddr, void *phys, u8 flags) {
    if (!dir || !vaddr || !phys || !paging_is_aligned(vaddr) || !paging_is_aligned(phys))
        return -STATUS_INVALID_ARG_ERROR;
    return paging_set(dir, vaddr, (u32)phys | flags);
}

int paging_map_range(PAGING_4GB_DIR *dir, void *start_vaddr, void *start_phys, u32 total_pages, u8 flags) {
    if (!dir || !start_vaddr || !start_phys || total_pages < 1) 
        return -STATUS_INVALID_ARG_ERROR;

    int res = STATUS_OK;
    for (u32 i = 0; i < total_pages; ++i) {
        res = paging_map_page(dir, start_vaddr, start_phys, flags);
        if (res != STATUS_OK)
            break;
        start_vaddr += PAGING_PAGE_SIZE;
        start_phys += PAGING_PAGE_SIZE;
    }
    return res;
}

int paging_map_to(PAGING_4GB_DIR *dir, void *vaddr, void *phys, void *phys_end, u8 flags) {
    if (!dir || !vaddr || !paging_is_aligned(vaddr)) 
        return -STATUS_INVALID_ARG_ERROR;
    if (!paging_is_aligned(phys) || !paging_is_aligned(phys_end))
        return -STATUS_INVALID_ARG_ERROR;
    if ((u32)phys_end < (u32)phys)
        return -STATUS_INVALID_ARG_ERROR;

    u32 total_bytes = phys_end - phys;
    u32 total_pages = total_bytes / PAGING_PAGE_SIZE;

    return paging_map_range(dir, vaddr, phys, total_pages, flags);
}

void* paging_align_address(void *addr) {
    if (!paging_is_aligned(addr)) {
        return (void*)((u32)addr + PAGING_PAGE_SIZE - ((u32)addr % PAGING_PAGE_SIZE));
    }
    return addr;
}

void* paging_align_address_to_lower_page(void *addr) {
    u32 uaddr = (u32)addr;
    uaddr -= (uaddr % PAGING_PAGE_SIZE);
    return (void*)uaddr;
}

void* paging_get_physical_address(PAGING_4GB_DIR *dir, void *vaddr) {
    if (!vaddr) return NULL;
    void* vaddr_new = (void*) paging_align_address_to_lower_page(vaddr);
    void* difference = (void*)((uint32_t) vaddr - (uint32_t) vaddr_new);
    return (void*)((paging_get(dir, vaddr_new) & 0xfffff000) + difference);
}